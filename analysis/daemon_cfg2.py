import pe_image, struct
img = pe_image.Image()
BASE = 0x7ff6ce700000
def q(r): return img.u64(r)
def s(r,w=True):
    b=img.data[r:r+200*(2 if w else 1)]
    return (b.decode('utf-16-le','ignore') if w else b.decode('ascii','ignore')).split('\x00')[0]
def pp(v,w=True):
    if v==0: return 'NULL'
    r=v-BASE if v>=BASE else v
    if 0<=r<len(img.data): return 'RVA 0x%X %r'%(r,s(r,w))
    return hex(v)
print('raw qwords 0xB4FC0..0xB5100')
for r in range(0xB4FC0,0xB5100,8):
    v=q(r)
    print('%06X: %016X  dlo=%-12d dhi=%-12d %s'%(r,v,struct.unpack('<I',img.data[r:r+4])[0],struct.unpack('<I',img.data[r+4:r+8])[0],pp(v) if (v>=BASE or v==0) else ''))
print()
print('decoded +8 layout (rbx=base+8):')
for base in range(0xB4FC0,0xB5360,0x28):
    off,name,typ,defv,desc=[q(base+i*8) for i in range(5)]
    dlo=typ&0xffffffff; dhi=typ>>32
    print('off=%3d name=%-36s dlo=%-3d dhi=%-3d def=0x%X desc=%s'%(off if off<1000 else -1,s(name) if name else '---',dlo,dhi,defv,pp(desc)))
