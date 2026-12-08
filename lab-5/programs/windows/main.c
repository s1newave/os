#include <windows.h>

int main(void) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE in = GetStdHandle(STD_INPUT_HANDLE);

    HANDLE file = CreateFile("file.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        return 1;
    }

    char buf[1024];
    DWORD n;
    while (ReadFile(file, buf, sizeof(buf), &n, NULL) && n > 0) {
        WriteFile(out, buf, n, NULL, NULL);
    }
    CloseHandle(file);

    DWORD mode;
    GetConsoleMode(in, &mode);
    SetConsoleMode(in, (mode | ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS) & ~ENABLE_QUICK_EDIT_MODE);

    INPUT_RECORD record;
    DWORD count;
    while (ReadConsoleInput(in, &record, 1, &count)) {
        if (record.EventType != MOUSE_EVENT) {
            continue;
        }

        MOUSE_EVENT_RECORD mouse = record.Event.MouseEvent;
        if (mouse.dwEventFlags != 0) {
            continue;
        }
        if (mouse.dwButtonState & RIGHTMOST_BUTTON_PRESSED) {
            break;
        }
        if (!(mouse.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED)) {
            continue;
        }

        char c;
        DWORD read;
        if (!ReadConsoleOutputCharacter(out, &c, 1, mouse.dwMousePosition, &read) || read != 1) {
            continue;
        }
        if (c == ' ' || c == '\0' || c == '\r' || c == '\n') {
            continue;
        }

        if (c >= 'A' && c <= 'Z') {
            c += 'a' - 'A';
        } else if (c >= 'a' && c <= 'z') {
            c -= 'a' - 'A';
        }

        WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        WriteConsoleOutputAttribute(out, &attr, 1, mouse.dwMousePosition, &read);
        WriteConsoleOutputCharacter(out, &c, 1, mouse.dwMousePosition, &read);
    }

    SetConsoleMode(in, mode);
}
