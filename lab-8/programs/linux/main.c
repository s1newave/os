#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char buf[13] = "";
sem_t s;
sem_t w;
int n;

typedef struct {
    char *text;
    int id;
    int max;
} thread_arg;

void *writer(void *arg) {
    thread_arg *t = arg;
    unsigned seed = t->id;

    for (;;) {
        sem_wait(&w);
        int half = strlen(t->text) / 2;
        memcpy(buf, t->text, half);
        usleep(rand_r(&seed) % (t->max * 100000));
        strcpy(buf + half, t->text + half);
        sem_post(&w);
        usleep(2000000 + rand_r(&seed) % 1000000);
    }
    return NULL;
}

void *reader(void *arg) {
    thread_arg *t = arg;
    unsigned seed = t->id;

    for (int row = 1; row <= 22; row++) {
        sem_wait(&s);
        n++;
        if (n == 1) {
            sem_wait(&w);
        }
        sem_post(&s);

        printf("\033[%d;%dH%-12s", row, t->id * 20, buf);
        fflush(stdout);

        sem_wait(&s);
        n--;
        if (n == 0) {
            sem_post(&w);
        }
        sem_post(&s);

        usleep(rand_r(&seed) % (t->max * 100000));
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    int wmax = argc > 1 ? atoi(argv[1]) : 10;
    int rmax = argc > 2 ? atoi(argv[2]) : 3;

    sem_init(&s, 0, 1);
    sem_init(&w, 0, 1);

    char *texts[] = {"Novosibirsk", "Semipalatink", "Ekaretinburg"};
    pthread_t wt[3];
    pthread_t rt[3];
    thread_arg wa[3];
    thread_arg ra[3];

    printf("\033[2J\033[H");
    for (int i = 0; i < 3; i++) {
        wa[i] = (thread_arg){texts[i], i + 1, wmax};
        ra[i] = (thread_arg){NULL, i + 1, rmax};
        pthread_create(&wt[i], NULL, writer, &wa[i]);
        pthread_create(&rt[i], NULL, reader, &ra[i]);
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(rt[i], NULL);
    }
    return 0;
}
