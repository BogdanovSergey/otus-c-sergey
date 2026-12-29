//SystemV
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    key_t key = ftok("/tmp", 'S');
    if (key == -1) { perror("ftok"); return 1; }

    int semid = semget(key, 1, 0666);  // open
    if (semid == -1) { perror("semget"); return 1; }

    // lock: -1
    struct sembuf lock = {0, -1, 0};
    // unlock: +1
    struct sembuf unlock = {0, 1, 0};


    // if process may be crash inside critical section
    
    //struct sembuf lock = {0, -1, SEM_UNDO};
    //struct sembuf unlock = {0, 1, SEM_UNDO};

    // lock -> CRITICAL SECTION -> unlock
    for (int i = 0; i < 10; ++i) {
        if (semop(semid, &lock, 1) == -1) {
            perror("semop lock"); return 1;
        }

        printf("proc %d: entered critical section\n", getpid());
        fflush(stdout);
        sleep(1);

        if (semop(semid, &unlock, 1) == -1) {
            perror("semop unlock"); return 1;
        }

        sleep(1);  // outside CS
    }

    return 0;
} 


//POSIX
/* #include <stdio.h>
#include <unistd.h>
#include <semaphore.h>

int main() {
    // open semaphore
    sem_t *sem = sem_open("/posix_sem", 0);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        return 1;
    }

    // lock -> CS -> unlock
    for (int i = 0; i < 10; ++i) {
        // catch & lock semaphore
        if (sem_wait(sem) == -1) {
            perror("sem_wait");
            sem_close(sem);
            return 1;
        }

        printf("proc %d: entered critical section\n", getpid());
        fflush(stdout);
        sleep(1); 

        // unlock semaphore & end CS
        if (sem_post(sem) == -1) {
            perror("sem_post");
            sem_close(sem);
            return 1;
        }

        sleep(1); 
    }

    // close semahore
    if (sem_close(sem) == -1) {
        perror("sem_close");
        return 1;
    }

    return 0;
} */