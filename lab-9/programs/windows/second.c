#include <windows.h>
#include <wchar.h>

int main(void) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE map = OpenFileMapping(FILE_MAP_ALL_ACCESS, FALSE, L"lab9_shared");
    wchar_t *shared = MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    HANDLE sem = OpenSemaphore(SYNCHRONIZE, FALSE, L"lab9_sem");
    wchar_t line[512];
    DWORD written;

    WriteConsole(out, line, swprintf(line, 512, L"Вторая программа: адрес разделяемой памяти: %p\n", shared), &written, NULL);
    WriteConsole(out, line, swprintf(line, 512, L"Вторая программа: до сигнала: \"%ls\"\n", shared), &written, NULL);

    WaitForSingleObject(sem, INFINITE);
    WriteConsole(out, line, swprintf(line, 512, L"Вторая программа: после сигнала: \"%ls\"\n", shared), &written, NULL);

    UnmapViewOfFile(shared);
    CloseHandle(sem);
    CloseHandle(map);
    return 0;
}
