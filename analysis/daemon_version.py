import pe_image
img=pe_image.Image(); BASE=0x7ff6ce700000
def q(r): return img.u64(r)
def s(r,n=120):
    b=img.data[r:r+n*2]
    return b.decode('utf-16-le','ignore').split('\x00')[0]
for base in range(0xAA4F0,0xAA5A0,8):
    obj=q(base)
    if not obj: continue
    r=obj-BASE
    nm=q(r)
    nr=nm-BASE
    print('0x%X obj=0x%X nameptr=0x%X name=%r ver=%d.%d'%(base,obj,nm,s(nr),img.u16(r+0xa),img.u16(r+0xc)))
