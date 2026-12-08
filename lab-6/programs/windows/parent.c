#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <wchar.h>

int wmain(void) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    wchar_t line[128];
    DWORD written;

    STARTUPINFO si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);

    HANDLE job = CreateJobObject(NULL, NULL);
    wchar_t cmd2[] = L"child-2.exe Борис";
    PROCESS_INFORMATION child1, child2;
    CreateProcess(NULL, cmd2, NULL, NULL, FALSE, CREATE_SUSPENDED, NULL, NULL, &si, &child2);
    AssignProcessToJobObject(job, child2.hProcess);
    ResumeThread(child2.hThread);

    wchar_t cmd1[] = L"child-1.exe Алиса";
    CreateProcess(NULL, cmd1, NULL, NULL, FALSE, 0, NULL, NULL, &si, &child1);

    for (int step = 1; step <= 15; step++) {
        WriteConsole(out, line, swprintf(line, 128, L"Родитель: шаг %d\n", step), &written, NULL);
        if (step == 7) {
            TerminateProcess(child1.hProcess, 0);
            WriteConsole(out, line, swprintf(line, 128, L"Родитель: уничтожен первый дочерний процесс\n"), &written, NULL);
        }
        if (step == 11) {
            TerminateJobObject(job, 0);
            WriteConsole(out, line, swprintf(line, 128, L"Родитель: уничтожен второй дочерний процесс с потомком\n"), &written, NULL);
        }
        Sleep(1000);
    }

    CloseHandle(job);
    CloseHandle(child2.hThread);
    CloseHandle(child2.hProcess);
    CloseHandle(child1.hThread);
    CloseHandle(child1.hProcess);
    return 0;
}
