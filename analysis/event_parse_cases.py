import re
p = r'C:\serverside_re\achievement\analysis\decomp\ParseAchievementEvent.cpp.c'
lines = open(p, encoding='utf-8', errors='replace').read().splitlines()
# find function 127F0 boundaries
start = next(i for i,l in enumerate(lines) if l.startswith('// ===== sub_127F0'))
end = next((i for i,l in enumerate(lines) if i>start and l.startswith('// ===== sub_')), len(lines))
body = lines[start:end]

events = {}   # id -> dict
cur = None
for ln in body:
    m = re.search(r'case 0x([0-9a-f]+):', ln)
    if m:
        cur = m.group(1)
        events.setdefault(cur, {'size':None,'vt':[],'lines':[]})
        continue
    # explicit if-branches for high ids
    m = re.search(r'iVar9 == 0x([0-9a-f]+)', ln)
    if m:
        cur = m.group(1)
        events.setdefault(cur, {'size':None,'vt':[],'lines':[]})
        continue
    m = re.search(r'if \(0x709 < iVar9\)', ln)
    if m:
        cur = None
        continue
    if cur:
        events[cur]['lines'].append(ln.strip())

for eid in sorted(events, key=lambda x:int(x,16)):
    d = events[eid]
    for l in d['lines']:
        m = re.search(r'DAT_7ff6ce7b7428\s*,\s*(0x[0-9a-f]+|0x[0-9a-f]+)\s*,\s*L"ParseAchievementEvent.cpp"', l)
        if m and d['size'] is None:
            d['size'] = m.group(1)
        m = re.search(r'\*plVar7 = \(longlong\)(Achievement\w+Event)::vftable', l)
        if m:
            v = m.group(1)
            if v != 'AchievementEvent' and v not in d['vt']:
                d['vt'].append(v)
    print(eid, 'size='+str(d['size']), 'vt='+','.join(d['vt']))
