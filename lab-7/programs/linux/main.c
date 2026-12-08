#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char buk[] = "abcdefghijklmnopqrst";
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int number;
    int column;
    char *color;
    int enable_step;
    int test_step;
} thread_arg;

void *print_thread(void *arg) {
    thread_arg *t = arg;
    unsigned seed = t->number;
    int cancellable = 0;

    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL);

    for (int k = 0; k < 20; k++) {
        if (k == t->enable_step) {
            pthread_mutex_lock(&lock);
            printf("\033[23;1H\033[1;33mШаг 13: нить 3 разрешила отмену в отложенном режиме");
            fflush(stdout);
            pthread_mutex_unlock(&lock);
            pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);
            pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);
            cancellable = 1;
        }

        int oldstate;
        pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &oldstate);
        pthread_mutex_lock(&lock);
        printf("\033[%02d;%dH%s", k + 1, t->column, t->color);
        for (int j = 0; j < t->number * 2; j++) {
            printf("%c", buk[k]);
        }
        printf("\n");
        if (k == t->test_step) {
            printf("\033[24;1H\033[1;33mШаг 16-17: точка отмены нити 3");
            fflush(stdout);
        }
        pthread_mutex_unlock(&lock);
        pthread_setcancelstate(oldstate, NULL);

        if (k == t->test_step) {
            pthread_testcancel();
        }

        pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL);
        usleep(t->number * 200000 + rand_r(&seed) % 500000);
        pthread_setcancelstate(cancellable ? PTHREAD_CANCEL_ENABLE : PTHREAD_CANCEL_DISABLE, NULL);
    }

    return NULL;
}

int main(void) {
    pthread_t tid1, tid2, tid3;
    thread_arg first = {1, 20, "\033[1;34m", -1, -1};
    thread_arg second = {2, 40, "\033[1;32m", -1, -1};
    thread_arg third = {3, 60, "\033[1;31m", 12, 15};

    printf("\033[2J\033[H");
    pthread_create(&tid1, NULL, print_thread, &first);
    pthread_create(&tid2, NULL, print_thread, &second);
    pthread_create(&tid3, NULL, print_thread, &third);

    for (int k = 0; k < 20; k++) {
        pthread_mutex_lock(&lock);
        printf("\033[%02d;1H\033[1;37m%c++\n", k + 1, buk[k]);
        if (k == 5) {
            printf("\033[21;1H\033[1;33mШаг 6: попытка отмены нити 1 (отмена запрещена)");
            fflush(stdout);
            pthread_cancel(tid1);
        }
        if (k == 10) {
            printf("\033[22;1H\033[1;33mШаг 11: попытка отмены нити 3 (отмена запрещена)");
            fflush(stdout);
            pthread_cancel(tid3);
        }
        pthread_mutex_unlock(&lock);
        usleep(500000);
    }

    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);
    pthread_join(tid3, NULL);

    getchar();
    printf("\033[0m\n");
    return 0;
}
