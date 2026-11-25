# scratch helper (area "data"): find vtable slot 0x70 calls on DataManager table slots
import json,re
TABLE_OFFS={0x80:'achievement',0xe0:'achievement-register',0x140:'bossnpc',0x200:'effect',
 0x260:'faction',0x2c0:'fielditem',0x320:'filter',0x3e0:'item',0x380:'item-brand',
 0x440:'itemtransformrecipe',0x4a0:'npc',0x500:'quest',0x560:'skill3',0x5c0:'skill-inheritance',
 0x620:'skill-training-room-group',0x680:'skill-training-room-subject',0x6e0:'skillvariation3',
 0x740:'teleport',0x7a0:'tendency-field',0x800:'zoneenv2'}
F={f['begin']:f for f in json.load(open('functions.json',encoding='utf-8'))['funcs']}
lines=open('disasm_annotated.txt',encoding='utf-8',errors='replace').read().splitlines()
addr_re=re.compile(r'^\s*([0-9a-f]{5})\s')
cur=None; buf=[]
def flush():
    if not cur: return
    f=F.get(cur)
    if not f: return
    name=f.get('name') or ('sub_%05X'%cur)
    for i,l in enumerate(buf):
        m=re.search(r'\[r\w+ \+ 0x([0-9a-f]+)\]',l)
        if m and int(m.group(1),16) in TABLE_OFFS:
            w='\n'.join(buf[i:i+10])
            if re.search(r'call\s+qword ptr \[r\w+ \+ 0x70\]',w):
                o=l.strip().split()[0]
                print('%s %-52s %-30s +0x%x  @%s' % (o,name,TABLE_OFFS[int(m.group(1),16)],int(m.group(1),16),o))
for line in lines:
    m=addr_re.match(line)
    if not m: continue
    a=int(m.group(1),16)
    if a not in F: continue
    if a!=cur:
        flush(); cur=a; buf=[]
    buf.append(line)
flush()
