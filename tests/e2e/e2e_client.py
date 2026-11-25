#!/usr/bin/env python3
"""E2E smoke test for the reconstructed AchievementDaemon.

Drives a fake game cluster against the test instance (127.0.0.1:22300) and a fake
manager against 32300, per analysis/WIRE_PROTOCOL.md:

  game:   hello cmd1 "hiih" (packetVersion=9, eventVersion=24, clusterId=7801 from 127.0.0.1)
          -> expect cmd2 {2, 7801}
          ping cmd3 "hqh" (count, clusterId) -> expect cmd5 echo
          event cmd5: 40-byte event header + descriptor fields (debug 0x76D add-register)
  manage: hello cmd1 "hi" (version=4) -> expect cmd2

Then checks AchievementDB_RE.dbo.Register for the debug-added row (via pyodbc-free check:
we only verify the daemon log shows the event processed; DB check is done by the runner).
"""
import socket
import struct
import sys
import time

GAME_PORT = 22300
MANAGE_PORT = 32300
CLUSTER = 7801


def frame(cmd, payload):
    return struct.pack("<HH", 4 + len(payload), cmd) + payload


def recv_frame(sock):
    hdr = b""
    while len(hdr) < 4:
        chunk = sock.recv(4 - len(hdr))
        if not chunk:
            raise ConnectionError("eof in header")
        hdr += chunk
    length, cmd = struct.unpack("<HH", hdr)
    body = b""
    while len(body) < length - 4:
        chunk = sock.recv(length - 4 - len(body))
        if not chunk:
            raise ConnectionError("eof in body")
        body += chunk
    return cmd, body


PCDBID = 0x1122334455
TID = 0x1111
REG_ID = 174      # teleport-count: persistent, max-value 5000 (no 100 clamp)
REG_DELTA = 7
PCNAME = "RETestPc"


def event_header(event_id, tid=TID, hint=0):
    # frame cmd word is consumed by the format's first 'h'; body is q,q,q,q,H,H
    return struct.pack("<qqqqHH", int(time.time()), tid, PCDBID, hint, event_id, CLUSTER)


def drain(sock, seconds=2.0, label="game"):
    """Read async frames for a while; return list of (cmd, body)."""
    out = []
    sock.settimeout(seconds)
    try:
        while True:
            cmd, body = recv_frame(sock)
            out.append((cmd, body))
            print("async from %s: cmd=%d len=%d" % (label, cmd, len(body)))
    except (socket.timeout, ConnectionError):
        pass
    return out


def db_register_rows():
    import subprocess
    sqlcmd = r"C:\Program Files\Microsoft SQL Server\Client SDK\ODBC\170\Tools\Binn\SQLCMD.EXE"
    q = ("SELECT RegisterId, RegisterVersion, RegisterValue FROM dbo.Register "
         "WHERE PcId=%d ORDER BY RegisterId" % PCDBID)
    r = subprocess.run([sqlcmd, "-S", "localhost\\SQLEXPRESS", "-d", "AchievementDB_RE",
                        "-E", "-Q", q, "-W", "-s", "|"], capture_output=True, text=True, timeout=30)
    rows = []
    for line in r.stdout.splitlines():
        parts = [p.strip() for p in line.split("|")]
        if len(parts) == 3 and parts[0].isdigit():
            rows.append(tuple(int(p) for p in parts))
    return rows


def main():
    ok = True

    # The test daemon may already hold the Pc in memory from a previous run; the debug
    # event adds +7 to whatever value is persisted, so compare against the current row.
    before = db_register_rows()
    prev = next((r[2] for r in before if r[0] == REG_ID), 0)
    expected_value = prev + REG_DELTA
    print("Register id=%d before=%d, expecting value %d" % (REG_ID, prev, expected_value))

    # --- game channel ---
    s = socket.create_connection(("127.0.0.1", GAME_PORT), timeout=10)
    # hello: cmd1, i packetVersion=9, i eventVersion=24, h clusterId
    s.sendall(frame(1, struct.pack("<iih", 9, 24, CLUSTER)))
    cmd, body = recv_frame(s)
    print("game hello reply: cmd=%d body=%s" % (cmd, body.hex()))
    if cmd != 2 or struct.unpack("<h", body[:2])[0] != CLUSTER:
        print("FAIL: expected cmd2 clusterId=%d" % CLUSTER)
        ok = False
    else:
        print("PASS: game hello authenticated")

    # ping: cmd4 (original table at RVA 0xAEB60), q count, h clusterId
    s.sendall(frame(4, struct.pack("<qh", 424242, CLUSTER)))
    cmd, body = recv_frame(s)
    print("game ping reply: cmd=%d body=%s" % (cmd, body.hex()))
    if cmd != 5 or struct.unpack("<qh", body[:10]) != (424242, CLUSTER):
        print("FAIL: expected cmd5 echo {5, 424242, %d}" % CLUSTER)
        ok = False
    else:
        print("PASS: ping echo")

    # EVENT_PCLOGIN 0x709: fields hhhccccccccqccs after the event header
    login_fields = struct.pack("<hhh", 1, 80, 0)          # worldId, level, mastery_level
    login_fields += struct.pack("<BBBBBBBB", 0, 0, 100, 100, 100, 1, 1, 1)  # faction..job
    login_fields += struct.pack("<q", PCDBID)              # pcid
    login_fields += struct.pack("<BB", 0, 0)               # duel grades
    login_fields += struct.pack("<H", len(PCNAME)) + PCNAME.encode("utf-16-le")  # pcname
    s.sendall(frame(6, event_header(0x709) + login_fields))
    async1 = drain(s, 8.0)
    if any(c == 7 for c, _ in async1):
        print("PASS: pc login produced cmd7 full-state update")
    else:
        print("FAIL: expected cmd7 after EVENT_PCLOGIN, got %s" % [c for c, _ in async1])
        ok = False

    # debug event 0x76D (add register): h register_id + q value
    s.sendall(frame(6, event_header(0x76D) + struct.pack("<hq", REG_ID, REG_DELTA)))
    drain(s, 2.0)
    print("PASS: debug add-register event sent")

    # --- manage channel: hello + pc-login check ---
    m = socket.create_connection(("127.0.0.1", MANAGE_PORT), timeout=10)
    m.sendall(frame(1, struct.pack("<i", 4)))  # manage hello: i version=4
    cmd, body = recv_frame(m)
    print("manage hello reply: cmd=%d body=%s" % (cmd, body.hex()))
    if cmd != 2:
        print("FAIL: expected manage cmd2")
        ok = False
    else:
        print("PASS: manage hello authenticated")

    # manage cmd5 "hqq": pcdbid, tid -> expect cmd7 "hqqc" result=1 (pc loaded)
    m.sendall(frame(6, struct.pack("<qq", PCDBID, TID)))
    cmd, body = recv_frame(m)
    print("manage check reply: cmd=%d body=%s" % (cmd, body.hex()))
    if cmd == 7 and len(body) >= 17 and body[16] == 1:
        print("PASS: manage pc-login check says loaded (result=1)")
    else:
        print("FAIL: expected manage cmd7 result=1")
        ok = False
    m.close()

    # --- close game session; daemon flushes pending registers to the DB ---
    s.close()
    print("game session closed; waiting for flush...")
    deadline = time.time() + 20
    rows = []
    while time.time() < deadline:
        time.sleep(3)
        rows = db_register_rows()
        if any(r[0] == REG_ID and r[2] == expected_value for r in rows):
            break
    print("Register rows for PcId=%d: %s (expected id=%d value=%d)" %
          (PCDBID, rows, REG_ID, expected_value))
    if any(r[0] == REG_ID and r[2] == expected_value for r in rows):
        print("PASS: debug register persisted to AchievementDB_RE.dbo.Register")
    else:
        print("FAIL: register row (id=%d, value=%d) not found in DB" % (REG_ID, expected_value))
        ok = False

    print("E2E RESULT:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
