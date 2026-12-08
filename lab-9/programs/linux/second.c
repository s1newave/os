#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <stdio.h>

int main(void) {
    int shmid = shmget(12345, 4096, 0666);
    char *shared = shmat(shmid, NULL, 0);
    int semid = semget(12345, 1, 0666);

    printf("Вторая программа: адрес разделяемой памяти: %p\n", shared);
    printf("Вторая программа: до сигнала: \"%s\"\n", shared);

    struct sembuf down = {0, -1, 0};
    semop(semid, &down, 1);
    printf("Вторая программа: после сигнала: \"%s\"\n", shared);

    shmdt(shared);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(semid, 0, IPC_RMID);
    return 0;
}
