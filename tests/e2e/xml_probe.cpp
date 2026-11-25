// Probe the companion XmlReader_sv64.dll using the real BloodLib/XmlReader.h ABI:
// read AchievementRegisterData.xml and print id/alias attributes of register records.
#include <winsock2.h>
#include <windows.h>
#include <cstdio>
#include <cwchar>
#include "../../AchievementDaemon/src/BloodLib/XmlReader.h"

int wmain() {
    HMODULE m = LoadLibraryW(L"C:\\serverside_re\\achievement\\AchievementDaemon\\build\\XmlReader_sv64.dll");
    if (!m) { printf("load fail %lu\n", GetLastError()); return 1; }
    auto CreateXmlReader = (blood::IXmlReader* (*)())GetProcAddress(m, "CreateXmlReader");
    auto DestroyXmlReader = (void (*)(blood::IXmlReader*))GetProcAddress(m, "DestroyXmlReader");
    auto GetInterfaceVersion = (const wchar_t* (*)())GetProcAddress(m, "GetInterfaceVersion");
    if (!CreateXmlReader) { printf("no CreateXmlReader\n"); return 1; }
    printf("version %ls\n", GetInterfaceVersion());
    blood::IXmlReader* r = CreateXmlReader();
    blood::IXmlDoc* doc = r->ReadFile(L"D:\\service\\AchievementDaemon\\data\\AchievementRegisterData.xml");
    if (!doc || !doc->IsValid()) { printf("doc invalid\n"); return 1; }
    blood::IXmlElement* root = doc->GetRootElement();
    printf("root name=%ls attrs=%d\n", root->GetName(), root->GetAttributeCount());
    int n = 0;
    for (blood::IXmlElement* e = root->GetFirstChildElement(); e && n < 4; e = e->GetNextSiblingElement(), ++n) {
        const wchar_t* id = e->GetAttribute(L"id");
        const wchar_t* alias = e->GetAttribute(L"alias");
        printf("child[%d] name=%ls id=%ls alias=%ls\n", n, e->GetName(),
               id ? id : L"(null)", alias ? alias : L"(null)");
    }
    for (blood::IXmlElement* e = root->GetFirstChildElement(); e; e = e->GetNextSiblingElement()) {
        const wchar_t* alias = e->GetAttribute(L"alias");
        if (alias && wcsstr(alias, L"pc-level")) {
            printf("pc-level record attrs:\n");
            for (int i = 0; i < e->GetAttributeCount(); ++i)
                printf("  [%d] %ls = %ls\n", i, e->GetAttributeName(i), e->GetAttributeValue(i));
            break;
        }
    }
    fflush(stdout);
    DestroyXmlReader(r);
    return 0;
}
