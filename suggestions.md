# Suggestions for reverse-engineering a sibling daemon

Lessons from rebuilding `AchievementDaemon.exe` (0.0.210.567) as clean C++17.
The same workflow and the same classes of traps apply to `AccountInventoryDaemon`,
`CraftDaemon`, `ArenaLobby`, etc. under `D:\service\*\bin\`.

## 1. Ground rules

- Treat `D:\service\` as **read-only**. Never patch, rename or overwrite the production
  exe/DLLs/data. Take a **read-only process memory dump** instead.
- Use a **copy of the production DB** (`AchievementDB_RE` on `localhost\SQLEXPRESS`)
  for all writes. Never point a test daemon at the production database.
- Test on **offset ports** (e.g. 22300/32300) while production holds 22200/32200.
- Before killing "test daemons", verify the **current** production PID/path. PIDs change
  after restarts; a blind `kill -ne <oldpid>` once took production down.
- Harness-spawned processes have no console. Launch daemons with a console wrapper
  (`console_launch.exe`, `AllocConsole()`), or they take service mode / fail the
  `GetConsoleWindow()` check.
- Keep all work in one repo; commit early and push to the sibling naming pattern
  (`claderino/<name>-server-re`, private, branch `main`).

## 2. Toolchain that worked

1. **Dump → rebuild PE**: `analysis/rebuild_pe.py` turns the process dump back into a
   runnable image; `AchievementDaemon.oracle.dll` (entry patched, exports callable by RVA)
   lets you call the **original** functions from a test harness.
2. **Ghidra headless** decompilation into `analysis/decomp/*.c`; build
   `functions.tsv`/`names_manual.json` (1,188 funcs / 854 names here).
3. **Align to an already-reversed sibling** (`ranking`) via instruction-shape
   similarity (`analysis/align2.py`, 721 pairs). Ranking has the same BloodLib framework,
   XML reader and console DLL — most framework code can be ported nearly verbatim.
4. Implement in `src/{BloodLib, Achievement, DataReader}` with `build.bat`
   (MSVC 14.44, `/MT`, `ws2_32 odbc32 advapi32 ... iphlpapi` when needed).
5. Verify by three independent means: `--version` table, **oracle differential tests**,
   and a **live e2e client** on offset ports.

## 3. Traps we hit (all are likely in siblings)

### Binary/ABI
- **Command/handler tables are not indexed like you assume.** Dump the raw table from
  the oracle DLL and *test the live original* with crafted frames. Ours had
  game ping=4/event=6/batch=7 and manage ping=4/check=6; we initially used 3/5/6 and
  only found it because the live game daemon sent cmd4 and our log said
  "invalid command". Read the table, don't trust the first decompiled guess.
- **Struct offsets drift by one field.** `RegisterDef` had three `u16`s before `id`
  where the original had four; `id` landed at +6 instead of +8 and every lookup by id
  silently failed. Add `static_assert(offsetof(...))` for every ABI-critical struct.
- **va_list ABI**: MSVC x64 `va_list` is `char*`. The original's Compose/Decompose take
  `va_list*` (a qword array of pointers), while our `ComposeFormatV` takes it by value;
  passing `&va_list` to the original produced garbage. Pointer arrays work.
- **`Packet_Decompose` must return the engine's byte count** — returning 0 makes every
  handler think decomposition failed.
- **Pooled DB transactions**: `ReleaseTransaction` must reset `prepared`/`colsBound`
  or the next `Prepare` on a recycled statement fails with "Already called".
- **Register validation polarity**: read the decompiled condition literally. Ours had
  `!(...) && persistant` where the binary had `(...) && persistant` — quest-complete
  registers were dropped as "invalid subtype". Also parse every attribute used by
  validation (`party-battle-type`), or the original's log lines appear in yours.
- **Console DLL binary interface**: `bsConsole_sv64.dll` reads `LogBuffer+0x18` as an
  `ILogBufferRef*` (first word = vtable pointer, then slots 0/2). It also **stores the
  record pointer**, so `AddRef()` and keep records alive until window close; freeing
  immediately crashes inside the DLL. Our original-DLL attempt crashed; ranking's
  reconstructed DLL with the same interface works. Prefer the sibling's proven DLL if
  the original's private ABI can't be matched exactly.

### Runtime / state
- Timer queues: if you override `Daemon::Run`, the base class never creates `abi_.timers`;
  provide a process-wide queue lazily and **pump it every tick**. A `FlushTimer` must
  actually derive from `Timer` (vtable) and the log-thread manager must be `Init()`ed
  before `Start()` or it silently does nothing.
- Refcounting around replacement/teardown: `addOrReplace` on a channel races session
  close; hold your own reference across detach+release. `Free()` destroys recycled
  sessions; the pool destructor must not call `~Session()` on never-constructed slots.
- **Log file fidelity**: use `OPEN_ALWAYS` (not `CREATE_ALWAYS`) or every flush truncates
  the file; `FlushQueue` must call `WriteLog` once per detached chain, not once per
  record (otherwise every line is duplicated); write `file,line,(level),msg` with CRLF
  and no stray NUL.
- Event log rows are **fixed width** (67 fields: 7 header + 60 descriptor slots) with
  `tid` before `pcdbid`; pad unused slots with empty fields.
- If a console window is involved, route log records through the console's record
  interface (main pane), not just its status `Print`; clear the console hook before
  shutdown to avoid teardown races.

## 4. Verification recipes (do all of them)

1. `--version` output must match the original's component table byte-for-byte.
2. Oracle differential: call original `ComposeFields`/`DecomposeFields` by RVA and
   compare bytes/return values with yours. (`tests/e2e/diff_fixed.cpp`,
   `oracle_pkt.cpp`; note random-format harnesses may hit uninitialised CRT in the
   converted DLL.)
3. Protocol e2e against **your** daemon: hello/ping/PC-login/events/manage commands +
   DB row verification (`tests/e2e/e2e_client.py`).
4. **Log diff with the same config/data**: copy the original's config verbatim, point at
   the original data/cert paths, run each daemon ~60 s, then normalize volatile fields
   (timestamps, PIDs, session ids, pointers, ports, load time, ping counts) and diff
   (`analysis/log_compare/normalize.py`). This caught more bugs than any other test.
5. Window check (if GUI console): off-screen `PrintWindow` screenshot
   (`tests/e2e/capture_window.ps1`) — confirm log lines land in the main pane and the
   title is `<name> <version>`; click Shutdown and verify a clean exit.
6. Symbolize crashes with `tests/e2e/dmp_rva.py <tiny.dmp> <map> <addr...>` and
   `dmp_readmem.py` for object/vtable inspection.

## 5. Hard-won process advice

- Keep a `run\` harness: config on offset ports, `start_test.ps1`, status script,
  stderr/stdout captures; rebuild only after killing test daemons (the exe is locked).
- Save every differential artifact (`analysis/log_compare/`) — reviewers trust command
  output and files, not claims.
- Don't chase byte-identical runtime logs: timestamps, session ids and load times are
  inherently volatile. Match every *message*, file, line, level and ordering.
- When a restart or context switch happens, re-verify process identity, listeners and
  git state before continuing.
