import json, sys, io

_out = open(sys.argv[1], 'w', encoding='utf-8')
sys.stdout = _out
mods = sys.argv[2:]

d = json.load(open('functions.json', encoding='utf-8'))
funcs = d['funcs']
byrva = {f['begin']: f for f in funcs}
byname = {f.get('name', ''): f for f in funcs}

def nm(rva):
    f = byrva.get(rva)
    if not f:
        return 'sub_%05X' % rva
    return f.get('name') or ('sub_%05X' % rva)

for f in funcs:
    if mods and f.get('module') not in mods:
        continue
    print('=== %05X %s size=%d module=%s' % (f['begin'], nm(f['begin']), f['size'], f.get('module')))
    for s in f.get('strings', []):
        vals = s[1]
        print('   STR %06X %s' % (s[0], repr(vals[1] if len(vals) > 1 else vals[0])[:300]))
    for c in f.get('calls', []):
        print('   CALL %s' % nm(c))
    if f.get('imps'):
        print('   IMP %r' % (f['imps'],))
    if f.get('data'):
        print('   DATA %r' % ([hex(x) for x in f['data']],))
