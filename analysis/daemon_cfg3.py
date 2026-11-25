import pe_image, struct
img=pe_image.Image(); BASE=0x7ff6ce700000
def q(r): return img.u64(r)
def d(r): return struct.unpack_from('<I',img.data,r)[0]
def s(r,w=True,maxn=200):
    b=img.data[r:r+maxn*(2 if w else 1)]
    return (b.decode('utf-16-le','ignore') if w else b.decode('ascii','ignore')).split('\x00')[0]
print('def values:')
for base in range(0xB4FC0,0xB5360,0x28):
    off,name,typ,defv,desc=[q(base+i*8) for i in range(5)]
    if name==0: continue
    t=typ&0xffffffff; fl=typ>>32
    r=defv-BASE if defv>=BASE else defv
    dv = ''
    if 0<=r<len(img.data) and t in (1,3): dv='dword@0x%X=%d'%(r,d(r))
    elif t in (4,): dv='byte=%d'%(defv&0xff)
    print('off=0x%02X %-30s type=%d flags=%d def=0x%X %s desc=%r'%(off,s(name),t,fl,defv,dv,s(desc)))
print()
print('a44e0 GUID bytes:', ' '.join('%02X'%img.u8(r) for r in range(0xA44E0,0xA44F0)))
for r in (0xB6510,0x57ECC,0x5E5F8,0x53AAC,0x5E868,0x5E684,0x5E688,0x5E798,0x5E824):
    print('0x%X: dword=%d wstr=%r astr=%r'%(r,d(r),s(r),s(r,False)))
print()
print('strings 0x74C40..0x74D60 ascii:')
for r in range(0x74C40,0x74D60,8):
    t=s(r,False,60)
    if t and all(32<=ord(c)<127 for c in t): print('0x%X %r'%(r,t))
print()
print('hex 0x90600-.. base Daemon vtable:', ' '.join('%02X'%img.u8(r) for r in range(0x90600,0x90690)))
