# Analysis work-split (AchievementDaemon.exe)

All agents: analysis only, model `opencode/hy4-flash-free`, read `AGENT_BRIEF.md` first.
Directory ownership: each agent writes exactly one `REPORT_<area>.md` + `names_<area>.json`.

| area | report | scope (source modules / RVAs / classes) |
|---|---|---|
| daemon | REPORT_daemon.md | AchievementDaemon.cpp, Daemon.cpp, DaemonConfig.cpp, UpdatePerfCounter.cpp, LogNetwork.cpp, Memory.cpp, MemoryManager.cpp/.h, RefCntObject.cpp, DataReaderLib_StlMemory.h, StringBuilder.cpp, main (CRT), CLI, service install, AchievementCounterSet, AchievementdFlushTimer |
| channels | REPORT_channels.md + WIRE_PROTOCOL.md | AchievementSessionHandler.cpp, Channel.cpp/.h, PacketBufferHandler.cpp, AchievementGame/ManageSessionHandler, AchievementGame/ManageChannel: hello, ping, dispatch tables, every packet |
| event_parse | REPORT_event_parse.md | ParseAchievementEvent.cpp (sub_127F0), AchievementEvent.cpp, AchievementEventList.cpp, Pc.cpp, the ~55 Achievement*Event classes: event id -> class + wire fields + layouts |
| event_process | REPORT_event_process.md | AchievementEventManager.cpp, ProcessAchievementEvent.cpp, ProcessAchievementItemEvent.cpp, event handlers (vtable slot 4), AchievementEventThread, PcUpdateQueue, AchievementLog.cpp |
| db | REPORT_db.md | AchievementDB.cpp, Db.cpp; every usp_* call vs db\procs\*.sql; cert file; transactions |
| data | REPORT_data.md | DataManager.cpp + its table template instances; data file groups, XML columns -> struct layouts, lookup API, matching-rule data |
| datareader | REPORT_datareader.md | the datareader library core (0x3A330..0x4F0A0): DataReader, DataReaderImpl, ElReaderImpl, AliasImpl, QuestTableImpl, BinaryDataFile, AutoKeyTable, AssociativeTable; crypto usage |
| framework_core | REPORT_framework_core.md | Log, LogFile, LogBuffer, LogMedia, AlertSender, CrashHandler, Thread, Timer, DelayedRelease - diff vs ranking's BloodLib |
| framework_net | REPORT_framework_net.md | Network, Port, Listener, Connection, Session, SessionBuffer, IoWorkerThread, Channel, PipeConsole, WindowConsole, WinServiceConsole, PacketBufferHandler - diff vs ranking |
| packet | REPORT_packet.md | Packet, PacketUtil, PacketBuffer, FragmentPacket, composer/decomposer classes; field engine spec verified - diff vs ranking |

Afterwards: merge names_*.json -> names_manual.json, re-export (`run_ghidra.ps1 -Export`), then the
implementation phase (BloodLib ported from ranking + new Achievement code), then tests.
