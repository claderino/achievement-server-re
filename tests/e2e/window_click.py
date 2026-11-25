import ctypes, sys
from ctypes import wintypes
u = ctypes.windll.user32
u.EnumChildWindows.argtypes = [wintypes.HWND, ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM), wintypes.LPARAM]
u.GetWindowTextW.argtypes = [wintypes.HWND, wintypes.LPWSTR, ctypes.c_int]

top = int(sys.argv[1])
label = sys.argv[2]
found = []
def cb(hwnd, lp):
    buf = ctypes.create_unicode_buffer(256)
    u.GetWindowTextW(hwnd, buf, 256)
    if buf.value == label:
        found.append(hwnd)
    return True
u.EnumChildWindows(top, ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)(cb), 0)
print(label, 'hwnds', found)
for h in found:
    print('click result', u.SendMessageW(h, 0x00F5, 0, 0))  # BM_CLICK
