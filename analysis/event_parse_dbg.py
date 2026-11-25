import re
p = r'C:\serverside_re\achievement\analysis\rtti_classes.txt'
rtti = {}
cur = None
for ln in open(p, encoding='utf-8', errors='replace'):
    m = re.match(r'class (\S+) : AchievementEvent', ln)
    if m:
        cur = {'name': m.group(1), 'vt': None, 'slot4': None, 'creators': []}
        rtti[cur['name']] = cur
        continue
    if cur is None:
        continue
    m = re.match(r'\s+vtable ([0-9A-F]+)', ln)
    if m:
        cur['vt'] = m.group(1)
        continue
    m = re.match(r'\s+slot\s+4 \(.*?\) (\S+)', ln)
    if m:
        cur['slot4'] = m.group(1)
        continue
    m = re.match(r'\s+set by\s+(\S+)', ln)
    if m:
        cur['creators'].append(m.group(1))
print(len(rtti))
for k in ('AchievementKillPcEvent','AchievementEquipItemEvent','AchievementKillNpcEvent','AchievementLog'):
    print(k, rtti.get(k))
