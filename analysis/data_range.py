# scratch helper (area "data"): print string entries of strings_with_rva.txt inside an RVA range
# usage: python data_range.py <lo> <hi> [A|W]
import sys
lo = int(sys.argv[1], 16)
hi = int(sys.argv[2], 16)
typ = sys.argv[3].upper() if len(sys.argv) > 3 else None
n = 0
with open('strings_with_rva.txt', encoding='utf-8', errors='replace') as f:
    for line in f:
        if not line.startswith('0x'):
            continue
        parts = line.split(None, 3)
        if len(parts) < 4:
            continue
        try:
            rva = int(parts[0], 16)
        except ValueError:
            continue
        if lo <= rva <= hi:
            if typ and parts[2] != typ:
                continue
            sys.stdout.write(line)
            n += 1
print('; entries:', n)
