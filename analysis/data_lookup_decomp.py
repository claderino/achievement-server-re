# scratch helper (area "data"): find table lookups in pseudo-C
import glob,re,os
TABLE_OFFS={0x80:'achievement',0xe0:'achievement-register',0x140:'bossnpc',0x200:'effect',
 0x260:'faction',0x2c0:'fielditem',0x320:'filter',0x3e0:'item',0x380:'item-brand',
 0x440:'itemtransformrecipe',0x4a0:'npc',0x500:'quest',0x560:'skill3',0x5c0:'skill-inheritance',
 0x620:'skill-training-room-group',0x680:'skill-training-room-subject',0x6e0:'skillvariation3',
 0x740:'teleport',0x7a0:'tendency-field',0x800:'zoneenv2'}
for path in glob.glob('decomp/*.c'):
    lines=open(path,encoding='utf-8',errors='replace').read().splitlines()
    cur='?'
    for i,l in enumerate(lines):
        if l.startswith('// ===== sub_'): cur=l.split()[2]
        if 'DAT_7ff6ce7b77c8' not in l: continue
        for m in re.finditer(r'DAT_7ff6ce7b77c8(?:\[0x([0-9a-f]+)\]|\s*\+\s*(0x[0-9a-f]+))',l):
            off=int(m.group(1) or m.group(2),16) if m.group(1) else int(m.group(2),16)
            if off in TABLE_OFFS:
                w='\n'.join(lines[i:i+12])
                if re.search(r'\+\s*0x70\b',w):
                    print('%s %-10s %-30s +0x%x' % (cur,os.path.basename(path),TABLE_OFFS[off],off))
