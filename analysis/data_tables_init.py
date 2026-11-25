import re
s=open('decomp/DataManager.cpp.c',encoding='utf-8',errors='replace').read()
i=s.find('// ===== sub_0EAA0'); j=s.find('// ===== sub_0F2F0'); t=s[i:j]
for l in t.splitlines():
    if re.search(r'param_1 \+ 0x[0-9a-f]+\).*(PTR_u_|PTR_DAT|\.xml|DAT_7ff6ce753aac|param_1 \+ 0xc74|param_1 \+ 0x864)',l):
        print(l.strip())
