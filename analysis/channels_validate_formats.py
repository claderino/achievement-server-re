import re
from pathlib import Path
from pe_image import Image
img=Image(); base=img.base; TABLE=0xBCD60
TYPES={0:'c',1:'h',2:'i',3:'q',4:'o',5:'s'}
expected={}
for eid in list(range(0x3e8,0x455))+list(range(0x700,0x771)):
    r=TABLE+40*eid; desc=img.u64(r)-base if base<=img.u64(r)<base+img.size else None
    if desc is None: continue
    n=img.u64(r+0x10); f=''
    for k in range(n):
        d=desc+8+0x20*k; f+=TYPES.get(img.u32(d),'?')
    expected[eid]=f
for fn in ['REPORT_channels.md','WIRE_PROTOCOL.md']:
    text=Path(fn).read_text(encoding='utf-8-sig')
    bad=[]
    for line in text.splitlines():
        m=re.match(r'\|\s*([0-9A-Fa-f]{4})\s*\|\s*`EVENT_[^`]+`\s*\|\s*`([^`]+)`',line)
        if not m: continue
        eid=int(m.group(1),16); f=m.group(2)
        if '36 ×' in f: f='q'*36
        if expected.get(eid)!=f: bad.append((m.group(1),f,expected.get(eid),len(f),len(expected.get(eid,''))))
    print(fn,'event rows checked',sum(1 for l in text.splitlines() if re.match(r'\|\s*[0-9A-Fa-f]{4}\s*\|\s*`EVENT_',l)),'bad',bad)
