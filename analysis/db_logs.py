import subprocess, re
rv = ['02D70','034F0','03CD0','041F0','046F0','04C60','051D0','054E0','05930','05BC0',
      '1FAC0','1FC40','1FE50','20000','200E0','20190','202D0','20350','20490','20630']
for r in rv:
    s = subprocess.run(['python','showfn.py',r], capture_output=True, text=True,
                       encoding='utf-8', errors='replace').stdout.splitlines()
    out = []
    for i, l in enumerate(s):
        if 'call' in l and '1cee0' in l:
            line = '?'; fmt = '?'
            for j in range(i-1, max(-1, i-16), -1):
                p = s[j]
                if line == '?':
                    m = re.search(r'r8d, (0x[0-9a-f]+|[0-9]+)', p)
                    if m: line = m.group(1)
                if fmt == '?':
                    m = re.search(r'; L"([^"]*)"', p)
                    if m and 'source\\Db.cpp' not in p and 'AchievementDB.cpp"' not in p:
                        fmt = m.group(1)
                if line != '?' and fmt != '?': break
            out.append((line, fmt))
    print('===', r, len(out))
    for x in out: print('  ', x)
