#include <windows.h>
#include <wchar.h>

int wmain(int argc, wchar_t *argv[]) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    wchar_t line[128];
    DWORD written;
    wchar_t *name = argc > 1 ? argv[1] : L"без имени";

    wchar_t cmd[128];
    swprintf(cmd, 128, L"grandchild-1.exe Вера %ls", name);
    STARTUPINFO si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi;
    CreateProcess(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);

    for (int step = 1; step <= 15; step++) {
        WriteConsole(out, line, swprintf(line, 128, L"Первый дочерний процесс (имя: %ls): шаг %d\n", name, step), &written, NULL);
        Sleep(700);
    }
    return 0;
}
