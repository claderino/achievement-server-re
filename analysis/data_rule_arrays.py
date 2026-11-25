import glob,re
pat=re.compile(r'DAT_7ff6ce7b77c8 \+ (0x1[cd e][0-9a-f]{2,3})')
for path in glob.glob('decomp/*.c'):
    cur='?'
    for l in open(path,encoding='utf-8',errors='replace'):
        if l.startswith('// ===== sub_'): cur=l.split()[2]
        m=pat.search(l)
        if m:
            print('%-10s %-38s %s' % (cur,path.split('/')[-1],l.strip()[:150]))
