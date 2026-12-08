#include <windows.h>
#include <wchar.h>

int main(void) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE map = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 4096, L"lab9_shared");
    wchar_t *shared = MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    HANDLE sem = CreateSemaphore(NULL, 0, 1, L"lab9_sem");
    wchar_t line[256];
    DWORD written;

    WriteConsole(out, line, swprintf(line, 256, L"Первая программа: адрес разделяемой памяти: %p\n", shared), &written, NULL);
    WriteConsole(out, line, swprintf(line, 256, L"Первая программа: ожидание 12 секунд\n"), &written, NULL);
    Sleep(12000);

    wcscpy(shared, L"Текст из разделяемой памяти");
    WriteConsole(out, line, swprintf(line, 256, L"Первая программа: текст записан в разделяемую память\n"), &written, NULL);
    ReleaseSemaphore(sem, 1, NULL);
    WriteConsole(out, line, swprintf(line, 256, L"Первая программа: семафор разрешён\n"), &written, NULL);

    char *block = VirtualAlloc(NULL, 1000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    WriteConsole(out, line, swprintf(line, 256, L"Первая программа: выделено 1000 байт по адресу %p\n", block), &written, NULL);

    for (int i = 0; i < 15; i++) {
        char *p = block + i * 400;
        WriteConsole(out, line, swprintf(line, 256, L"Запись '%c' по адресу %p (смещение %d)\n", 'a' + i, p, i * 400), &written, NULL);
        *p = 'a' + i;
    }

    VirtualFree(block, 0, MEM_RELEASE);
    UnmapViewOfFile(shared);
    CloseHandle(sem);
    CloseHandle(map);
    return 0;
}
