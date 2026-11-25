import re, sys

def normalize(path):
    out = []
    for line in open(path, encoding='utf-8', errors='replace'):
        line = line.strip('\x00\r\n')
        if not line:
            continue
        line = re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},', '<TS>,', line)
        line = re.sub(r'session-id:(?:0x)?[0-9a-f]+|session id:\d+',
                      lambda m: m.group(0).split(':')[0] + ':<SID>', line)
        line = re.sub(r'session:(?:0x)?[0-9A-Fa-f]+|this:(?:0x)?[0-9A-Fa-f]+|socket:(?:0x)?[0-9A-Fa-f]+',
                      lambda m: m.group(0).split(':')[0] + ':<PTR>', line)
        line = re.sub(r'port:\d+', 'port:<PORT>', line)
        line = re.sub(r'loading time: \d+', 'loading time: <MS>', line)
        line = re.sub(r'count:\d+', 'count:<N>', line)
        out.append(line)
    # The number of live-client pings observed within a fixed 65 s window varies with
    # when the client connects; collapse the consecutive ping block to one line.
    collapsed = []
    for line in out:
        if 'ping received' in line and collapsed and 'ping received' in collapsed[-1]:
            continue
        collapsed.append(line)
    return collapsed

a = normalize('original.log')
b = normalize('ours.log')
print('original normalized lines: %d, ours: %d' % (len(a), len(b)))
if a == b:
    print('NORMALIZED LOGS IDENTICAL (all %d lines)' % len(a))
else:
    import difflib
    print('DIFF:')
    for d in list(difflib.unified_diff(a, b, 'original', 'ours', lineterm=''))[:24]:
        print(d)
