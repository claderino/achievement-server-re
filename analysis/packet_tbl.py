# scratch (area "packet"): decode switch jump tables of the packet field engine.
#   python packet_tbl.py <table_rva_hex> <first_char_hex> <count>
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe_image import Image

img = Image()
tva = int(sys.argv[1], 16)
first = int(sys.argv[2], 16)
n = int(sys.argv[3], 16)
idx = [img.u8(tva + i) for i in range(n)]
out = []
for i, v in enumerate(idx):
    ch = first + i
    out.append("%s(%02X)=%d" % (chr(ch) if 0x20 <= ch < 0x7F else ".", ch, v))
print("byte table @%05X: %s" % (tva, " ".join(out)))
