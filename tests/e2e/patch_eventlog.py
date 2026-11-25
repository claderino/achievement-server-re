p = r"C:\serverside_re\achievement\AchievementDaemon\src\Achievement\AchievementLog.cpp"
s = open(p, encoding="utf-8", errors="replace").read()
start = s.index("        bool complete = true;", s.index("void AchievementLog::WriteEvents"))
end = s.index("        line_ += L\"\\r\\n\";", start)
new = r'''        bool complete = true;
        std::wstring slots[60];
        const EventDescriptor* desc = event->Descriptor();
        if (desc && desc->fields && desc->fieldCount > 0 && desc->fieldCount < 4096) {
            const u8* base = reinterpret_cast<const u8*>(event);
            for (int i = 0; i < desc->fieldCount; ++i) {
                const EventField& f = desc->fields[i];
                if (f.objectOffset < 0 || f.objectOffset > 0x1000) { complete = false; break; }
                const u8* p = base + f.objectOffset;
                // Descriptor aliasCode is the CSV slot for numeric fields. The original's
                // string fields use a byte-offset encoding (40 -> slot 30).
                int slot = f.aliasCode;
                if (f.type == EventFieldString && slot >= 10) slot -= 10;
                wchar_t value[256] = L"";
                switch (f.type) {
                case EventFieldU8:
                    _snwprintf_s(value, 256, L"%d", static_cast<int>(*reinterpret_cast<const i8*>(p)));
                    break;
                case EventFieldU16:
                    _snwprintf_s(value, 256, L"%d", static_cast<int>(*reinterpret_cast<const i16*>(p)));
                    break;
                case EventFieldU32:
                    _snwprintf_s(value, 256, L"%d", *reinterpret_cast<const i32*>(p));
                    break;
                case EventFieldU64:
                    _snwprintf_s(value, 256, L"%I64d", *reinterpret_cast<const i64*>(p));
                    break;
                case EventFieldO16: {
                    struct Guid { u32 d1; u16 d2, d3; u8 d4[8]; } g{};
                    memcpy(&g, p, sizeof(g));
                    _snwprintf_s(value, 256,
                        L"%08X-%04X-%04X-%02X%02X-%02X%02X-%02X%02X%02X%02X",
                        g.d1, g.d2, g.d3, g.d4[0], g.d4[1], g.d4[2], g.d4[3],
                        g.d4[4], g.d4[5], g.d4[6], g.d4[7]);
                    break;
                }
                case EventFieldString: {
                    const wchar_t* ss = *reinterpret_cast<wchar_t* const*>(p);
                    i16 n = 0;
                    if (f.lengthOffset >= 0 && f.lengthOffset < 0x1000)
                        n = *reinterpret_cast<const i16*>(base + f.lengthOffset);
                    if (ss && n > 0 && n < 128) wcsncpy_s(value, 256, ss, static_cast<size_t>(n));
                    break;
                }
                default:
                    complete = false;
                    break;
                }
                if (!complete) break;
                if (slot >= 0 && slot < 60) slots[slot] = value;
            }
        }
        if (complete) {
            for (const std::wstring& sv : slots) { line_.push_back(L','); line_ += sv; }
        }
'''
open(p, 'w', encoding='utf-8', newline='\n').write(s[:start] + new + s[end:])
print('patched', len(new), 'chars')
