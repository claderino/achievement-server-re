import struct
p = r'C:\serverside_re\achievement\analysis\AchievementDaemon.oracle.dll'
data = open(p, 'rb').read()
base = 0xAEB40
for off in range(base, 0xAEC10, 8):
    v = struct.unpack_from('<Q', data, off)[0]
    if v:
        print('%06x: %016x' % (off, v))
