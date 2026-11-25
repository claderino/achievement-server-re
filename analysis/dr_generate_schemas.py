# scratch (area "datareader"): emit C++ schema descriptors from the decoded image.
# usage: python dr_generate_schemas.py
import sys
from pe_image import Image

img = Image()
B = img.base
OUT = r'C:\serverside_re\achievement\AchievementDaemon\src\DataReader\Schemas.cpp'

# handle index -> descriptor RVA (verified against DataManager_Ctor at 0xEAA0).
HANDLES = {
    1: 0x6BE10, 2: 0x6B6A0, 3: 0x68350, 5: 0x67F70, 6: 0x64360,
    7: 0x64120, 8: 0x63F30, 9: 0x63690, 10: 0x63820, 11: 0x63070,
    12: 0x62F30, 13: 0x62C90, 14: 0x618D0, 15: 0x61680, 16: 0x614F0,
    17: 0x61300, 18: 0x61180, 19: 0x60F90, 20: 0x60D50, 21: 0x60BC0,
}


def u8(r): return img.u8(r)
def u16(r): return img.u16(r)
def u32(r): return img.u32(r)
def u64(r): return img.u64(r)
def i64(r):
    import struct
    return struct.unpack_from('<q', img.data, r)[0]


def in_image(p):
    return B <= p < B + len(img.data)


def wstr(a):
    if not a or not in_image(a):
        return None
    try:
        return img.cstr_w(a - B)
    except Exception:
        return None


def esc(s):
    if s is None:
        return 'nullptr'
    out = []
    for ch in s:
        o = ord(ch)
        if ch == '\\': out.append('\\\\')
        elif ch == '"': out.append('\\"')
        elif 32 <= o < 127: out.append(ch)
        else: out.append('\\u%04X' % o)
    return 'L"' + ''.join(out) + '"'


def ident(s):
    out = []
    for ch in s:
        if ch.isalnum(): out.append(ch)
        else: out.append('_')
    return ''.join(out)


def aux_array(a, count):
    """0x10-byte {u32 hash, wchar_t* name} entries; return list of names or None."""
    if not a or not in_image(a) or count <= 0 or count > 256:
        return None
    names = []
    for i in range(count):
        e = a - B + i * 0x10
        nm = wstr(u64(e + 8))
        if nm is None:
            return None
        names.append(nm)
    return names


class Gen:
    def __init__(self):
        self.lines = []
        self.aux_cache = {}

    def w(self, s=''):
        self.lines.append(s)

    def aux(self, a, count, tag):
        if not a or not in_image(a) or count <= 0:
            return 'nullptr'
        key = (a, count)
        if key in self.aux_cache:
            return self.aux_cache[key]
        names = aux_array(a, count)
        name = 'kAux_' + tag
        if names:
            self.w('static const EnumEntry %s[] = {' % name)
            for i, nm in enumerate(names):
                self.w('    { 0x%08Xu, %s },' % (u32(a - B + i * 0x10), esc(nm)))
            self.w('};')
        else:
            # Unknown auxiliary layout: keep the pointer's hash ids as opaque values with no names.
            self.w('static const EnumEntry %s[%d] = {};' % (name, count))
        self.aux_cache[key] = name
        return name

    def columns(self, arr, count, tag, depth=0):
        name = 'kCols_' + tag
        if not arr or not in_image(arr) or count <= 0:
            return 'nullptr', 0
        rows = []
        for i in range(count):
            c = arr - B + i * 0x58
            nm = wstr(u64(c)) or ''
            t = u8(c + 0x10)
            req = u8(c + 0x11)
            cnt = u8(c + 0x12)
            minc = u8(c + 0x13)
            mn = i64(c + 0x20)
            mx = i64(c + 0x28)
            enum_ptr = u64(c + 0x38)
            enum_cnt = u16(c + 0x40)
            enum_name = 'nullptr'
            dflt = None
            if enum_ptr and in_image(enum_ptr) and 0 < enum_cnt <= 127:
                ename = 'kEnum_%s_%d' % (tag, i)
                names = []
                for k in range(enum_cnt):
                    names.append(esc(wstr(u64(enum_ptr - B + k * 8))))
                self.w('static const wchar_t* const %s[] = { %s };' % (ename, ', '.join(names)))
                enum_name = ename
            elif enum_ptr and in_image(enum_ptr):
                dflt = wstr(enum_ptr)
            off = u16(c + 0x48)
            sz = u16(c + 0x4A)
            aux = u64(c + 8)
            auxname = self.aux(aux, max(1, cnt), tag + '_aux%d' % i)
            rows.append('    { %s, %s, %d, %d, %d, %d, %s, %s, %s, %s, %d, 0x%04X, 0x%04X },' % (
                esc(nm), auxname, t, req, cnt, minc,
                str(mn) + 'LL', str(mx) + 'LL',
                esc(dflt), enum_name, enum_cnt, off, sz))
        self.w('static const ColumnDesc %s[] = {' % name)
        for row in rows:
            self.w(row)
        self.w('};')
        return name, count

    def children(self, arr, count, tag):
        if not arr or not in_image(arr) or count <= 0:
            return 'nullptr', 0
        name = 'kChildren_' + tag
        # Generate all child column/aux arrays BEFORE opening the ChildDesc initializer.
        rows = []
        emitted = []
        saved = self.lines
        for i in range(count):
            self.lines = []
            e = arr - B + i * 0x20
            nm = wstr(u64(e))
            cols = u64(e + 8)
            n = u16(e + 0x18)
            size = u16(e + 0x1A)
            cn = 'nullptr'
            if cols and in_image(cols) and n:
                cn, _ = self.columns(cols, n, tag + '_child%d' % i)
            emitted.extend(self.lines)
            rows.append('    { %s, %s, %d, 0x%04X },' % (esc(nm), cn, n, size))
        self.lines = saved
        for line in emitted:
            self.w(line)
        self.w('static const ChildDesc %s[] = {' % name)
        for row in rows:
            self.w(row)
        self.w('};')
        return name, count

    def column_set(self, cs, tag):
        cols, nc = self.columns(u64(cs), u16(cs + 0x18), tag + '_base')
        kids, nk = self.children(u64(cs + 8), u16(cs + 0x1A), tag)
        return 'static const ColumnSet kSet_%s = { %s, %s, %d, %d, 0x%04X, 0x%04X };' % (
            tag, cols, kids, nc, nk, u16(cs + 0x1C), u16(cs + 0x1E))

    def descriptor(self, slot, handle_index):
        a = slot  # slot RVA is also the descriptor RVA; +0 holds the alias string pointer
        alias = wstr(u64(a))
        tag = ident(alias or ('slot%d' % slot))
        self.w('// handle %d, image descriptor %06X' % (handle_index, a))
        n_elem = u8(a + 0x18)
        ep = u64(a + 0x10) - B
        sets = []
        elems = []
        for i in range(n_elem):
            e = ep + i * 0x38
            ename = wstr(u64(e))
            self.w(self.column_set(u64(e + 0x10) - B, tag + '_e%d' % i))
            sets.append('kSet_%s_e%d' % (tag, i))
            elems.append('    { %s, %d, &%s },' % (esc(ename), u8(e + 8), sets[-1]))
        self.w('static const ElementDesc kElems_%s[] = {' % tag)
        for line in elems: self.w(line)
        self.w('};')
        self.w('static const TableSchemaDesc kSchema_%s = {' % tag)
        self.w('    %s, 0x%Xu, 0x%Xu, kElems_%s, %d, 0x%04X, 0x%Xu };' % (
            esc(alias), u32(a + 8), u32(a + 0xC), tag, n_elem, u16(a + 0x20), u32(a + 0x24)))
        return tag


def main():
    g = Gen()
    g.w('// Generated by analysis\\dr_generate_schemas.py from AchievementDaemon.unpacked.exe.')
    g.w('// Do not edit by hand: regenerate from the image if the schema interpretation changes.')
    g.w('#include "Schemas.h"')
    g.w()
    g.w('namespace achievement { namespace datareader {')
    g.w()
    tags = {}
    for handle in sorted(HANDLES):
        tags[handle] = g.descriptor(HANDLES[handle], handle)
        g.w()
    g.w('const TableSchemaDesc* const kSchemas[22] = {')
    for i in range(22):
        if i == 0 or i == 4:
            g.w('    nullptr, // unused handle %d' % i)
        elif i in tags:
            g.w('    &kSchema_%s,' % tags[i])
        else:
            g.w('    nullptr,')
    g.w('};')
    g.w()
    g.w('}} // namespace achievement::datareader')
    with open(OUT, 'w', encoding='utf-8', newline='\r\n') as f:
        f.write('\n'.join(g.lines) + '\n')
    print('wrote', OUT, len(g.lines), 'lines')


if __name__ == '__main__':
    main()
