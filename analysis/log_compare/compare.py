import re, collections

def load(p):
    out = []
    for line in open(p, encoding='utf-8', errors='replace'):
        line = line.strip('\x00 \r\n')
        m = re.match(r'^\d{4}/\d\d/\d\d-[\d:.]+,([^,]+),(\d+),\([^)]+\),(.*)$', line)
        if m:
            out.append((m.group(1) + ':' + m.group(2), m.group(3)))
    return out

a = load('original.log')
b = load('ours.log')
ca, cb = collections.Counter(a), collections.Counter(b)
print('original lines: %d, ours: %d' % (len(a), len(b)))
print('exact matching (file:line + message): %d unique' % len(set(ca) & set(cb)))
print('only in original (%d unique):' % len(set(ca) - set(cb)))
for x in list((set(ca) - set(cb)))[:12]:
    print('  ORIG %s %s' % (x[0], x[1][:150]))
print('only in ours (%d unique):' % len(set(cb) - set(ca)))
for x in list((set(cb) - set(ca)))[:12]:
    print('  OURS %s %s' % (x[0], x[1][:150]))
print('common (%d unique):' % len(set(ca) & set(cb)))
for x in list((set(ca) & set(cb)))[:8]:
    print('  BOTH %s %s' % (x[0], x[1][:120]))
