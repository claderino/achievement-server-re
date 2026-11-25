import pe_image,struct
img=pe_image.Image(); BASE=0x7ff6ce700000
def q(r): return img.u64(r)
def s(r,w=True,n=100):
    b=img.data[r:r+n*(2 if w else 1)]
    return (b.decode('utf-16-le','ignore') if w else b.decode('ascii','ignore')).split('\x00')[0]
print('counterset info struct at RVA 0xB6510 (0xA8 bytes):')
for r in range(0xB6510,0xB65B8,8):
    v=q(r); rr=v-BASE if v>=BASE else v
    extra=''
    if 0<=rr<len(img.data):
        extra = 'W=%r A=%r'%(s(rr),s(rr,False))
    print('%06X %016X d=%-10d %s'%(r,v,struct.unpack('<i',img.data[r:r+4])[0],extra))
print()
for r in (0x5E890,0x5E8B0,0x5E8D0,0x5E8F0,0x74918,0x741A8,0x741D0,0x74200,0x74150):
    print('0x%X W=%r A=%r'%(r,s(r),s(r,False)))
