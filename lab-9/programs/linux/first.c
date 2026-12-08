#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    int shmid = shmget(12345, 4096, IPC_CREAT | 0666);
    char *shared = shmat(shmid, NULL, 0);
    int semid = semget(12345, 1, IPC_CREAT | 0666);
    semctl(semid, 0, SETVAL, 0);

    printf("Первая программа: адрес разделяемой памяти: %p\n", shared);
    printf("Первая программа: ожидание 12 секунд\n");
    fflush(stdout);
    sleep(12);

    strcpy(shared, "Текст из разделяемой памяти");
    printf("Первая программа: текст записан в разделяемую память\n");
    struct sembuf up = {0, 1, 0};
    semop(semid, &up, 1);
    printf("Первая программа: семафор разрешён\n");

    shmdt(shared);
    return 0;
}
