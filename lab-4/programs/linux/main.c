#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>

void show(int width, int color, const char *text) {
    int length = (int)mbstowcs(NULL, text, 0);
    int pad = (width - length) / 2;
    printf("\033[%dm%*s%s\033[0m\n", color, pad, "", text);
    fflush(stdout);
}

int main(void) {
    setlocale(LC_ALL, "");

    struct winsize ws = {24, 80, 0, 0};
    ioctl(1, TIOCGWINSZ, &ws);

    FILE *file = fopen("file.txt", "r+");
    if (file == NULL) {
        show(ws.ws_col, 31, "Не удалось открыть file.txt");
        return 1;
    }

    struct flock lock = {F_WRLCK, SEEK_SET, 0, 0, 0};
    if (fcntl(fileno(file), F_SETLK, &lock) == -1) {
        show(ws.ws_col, 33, "Файл заблокирован, ожидание.");
        fcntl(fileno(file), F_SETLKW, &lock);
    }
    show(ws.ws_col, 32, "Блокировка установлена.");

    char data[1024];
    size_t n;
    while ((n = fread(data, 1, sizeof data, file)) > 0) {
        fwrite(data, 1, n, stdout);
    }
    fflush(stdout);

    sleep(8);

    lock.l_type = F_UNLCK;
    fcntl(fileno(file), F_SETLK, &lock);
    show(ws.ws_col, 32, "Блокировка снята.");
    fclose(file);
}
