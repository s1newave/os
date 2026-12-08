#include <windows.h>
#include <wchar.h>

void show(HANDLE out, SHORT width, WORD color, const wchar_t *text) {
    SHORT pad = (width - (SHORT)wcslen(text)) / 2;
    SetConsoleTextAttribute(out, color);
    for (SHORT i = 0; i < pad; i++) {
        WriteConsoleW(out, L" ", 1, NULL, NULL);
    }
    WriteConsoleW(out, text, (DWORD)wcslen(text), NULL, NULL);
    WriteConsoleW(out, L"\n", 1, NULL, NULL);
}

int main(void) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(out, &info);
    SHORT width = info.srWindow.Right - info.srWindow.Left + 1;

    HANDLE file = CreateFile(L"file.txt", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND) {
            show(out, width, FOREGROUND_RED, L"Файл file.txt не найден.");
            return 1;
        }
        if (error == ERROR_SHARING_VIOLATION) {
            show(out, width, FOREGROUND_RED | FOREGROUND_BLUE, L"Файл заблокирован другим экземпляром, ожидание.");
            while (1) {
                file = CreateFile(L"file.txt", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
                if (file != INVALID_HANDLE_VALUE) {
                    break;
                }
                Sleep(500);
            }
        }
    }

    show(out, width, FOREGROUND_GREEN, L"Файл удалось открыть.");
    SetConsoleTextAttribute(out, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    char buf[256];
    DWORD n;
    while (ReadFile(file, buf, sizeof(buf), &n, NULL) && n > 0) {
        WriteConsoleA(out, buf, n, NULL, NULL);
    }

    Sleep(5000);
    CloseHandle(file);
}
