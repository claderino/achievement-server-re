// concheck.cpp - writes GetConsoleWindow() result to a file, to verify console inheritance.
#include <windows.h>
#include <cstdio>
int wmain() {
    FILE* f = nullptr;
    fopen_s(&f, "C:\\serverside_re\\achievement\\run\\concheck.txt", "w");
    if (f) { fprintf(f, "GetConsoleWindow=%p GetStdHandle(stdout)=%p\n", GetConsoleWindow(), GetStdHandle(STD_OUTPUT_HANDLE)); fclose(f); }
    return 0;
}
