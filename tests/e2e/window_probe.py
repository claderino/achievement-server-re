import ctypes, sys, time
from ctypes import wintypes

u = ctypes.windll.user32
u.EnumWindows.argtypes = [ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM), wintypes.LPARAM]
u.EnumChildWindows.argtypes = [wintypes.HWND, ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM), wintypes.LPARAM]
u.GetWindowTextW.argtypes = [wintypes.HWND, wintypes.LPWSTR, ctypes.c_int]
u.GetWindowThreadProcessId.argtypes = [wintypes.HWND, ctypes.POINTER(wintypes.DWORD)]

target = int(sys.argv[1])
action = sys.argv[2] if len(sys.argv) > 2 else 'read'
found = []

def cb_child(hwnd, lp):
    buf = ctypes.create_unicode_buffer(4096)
    u.GetWindowTextW(hwnd, buf, 4096)
    t = buf.value
    if t.strip():
        found.append((hwnd, t[:200]))
    return True

def cb_top(hwnd, lp):
    pid = wintypes.DWORD()
    u.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
    if pid.value != target:
        return True
    buf = ctypes.create_unicode_buffer(512)
    u.GetWindowTextW(hwnd, buf, 512)
    found.append(('TOP', hwnd, buf.value))
    u.EnumChildWindows(hwnd, ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)(cb_child), 0)
    return True

u.EnumWindows(ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)(cb_top), 0)
if action == 'close':
    for item in found:
        if item[0] == 'TOP':
            hwnd = item[1]
            print('closing hwnd', hwnd, item[2])
            u.PostMessageW(hwnd, 0x0010, 0, 0)  # WM_CLOSE
else:
    for item in found:
        print(item)
