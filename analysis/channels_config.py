from pe_image import Image
img=Image(); base=img.base
for r in range(0xB4FC0,0xB5360,40):
    vals=[img.u64(r+8*i) for i in range(5)]
    def p(v):
        if base <= v < base+img.size:
            x=v-base
            s=img.str_at(x)
            return '%05X%s'%(x,(' '+repr(s[1])) if s else '')
        return str(v)
    print('%05X'%r, ' | '.join(p(v) for v in vals))
