#include <windows.h>
#include <wchar.h>

int wmain(int argc, wchar_t *argv[]) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    wchar_t line[128];
    DWORD written;
    wchar_t *name = argc > 1 ? argv[1] : L"без имени";
    wchar_t *parent = argc > 2 ? argv[2] : L"без имени";

    for (int step = 1; step <= 15; step++) {
        WriteConsole(out, line, swprintf(line, 128, L"Второй внук (имя: %ls, родитель: %ls): шаг %d\n", name, parent, step), &written, NULL);
        Sleep(1900);
    }
    return 0;
}
