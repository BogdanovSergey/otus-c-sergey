//SystemV
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <stdio.h>
#include <stdlib.h>

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

int main() {
    key_t key = ftok("/tmp", 'S');
    if (key == -1) { perror("ftok"); return 1; }

    int semid = semget(key, 1, IPC_CREAT | 0666);
    if (semid == -1) { perror("semget"); return 1; }

    union semun arg;
    arg.val = 1;                    // 1 resource
    if (semctl(semid, 0, SETVAL, arg) == -1) {
        perror("semctl");
        return 1;
    }

    // DELETE SEMAPHORE
    //semctl(semid, 0, IPC_RMID, NULL);

    printf("Semaphore initialized (1 = unlocked)\n");
    return 0;

    // array of semaphores use
    // array of 4 semaphores
    //int semid = semget(key, 4, IPC_CREAT | 0666);
    //if (semid == -1) { perror("semget"); return 1; }

    //union semun arg;

    // 1. semaphor 0 — cs
    //arg.val = 1;
    //semctl(semid, 0, SETVAL, arg);

    // 2. semaphore 1 — 3 resources
    //arg.val = 3;
    //semctl(semid, 1, SETVAL, arg);

    // 3. semaphore 2 и 3 — 1 resource for each other
    //arg.val = 1;
    //semctl(semid, 2, SETVAL, arg);
    //semctl(semid, 3, SETVAL, arg);

    // delete semaphore from array by id 
    // semctl(semid, 0, IPC_RMID, NULL);

    //return 0;
}


/* #include <sys/types.h>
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

    // lock → CRITICAL SECTION → unlock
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


    // // array of semaphores use
    // key_t key = ftok("/tmp", 'S');
    // int semid = semget(key, 4, 0666);

    // struct sembuf ops[2];

    // //Catch (semaphore 0) and (semaphore with 3 resources)
    // ops[0] = (struct sembuf){0, -1, 0};   // lock sem0
    // ops[1] = (struct sembuf){1, -1, 0};   // get 1 resource from sem1

    // semop(semid, ops, 2);

    // printf("Locked sem0 and 1 resource from sem1\n");

    // //do some actions

    // //Free
    // ops[0] = (struct sembuf){0, 1, 0};    // unlock sem0
    // ops[1] = (struct sembuf){1, 1, 0};    // +1 to sem1
    // semop(semid, ops, 2);
    // return 0;
} */

//POSIX
//ls /dev/shm
//ls -l /dev/shm/sem.posix_sem

/* #include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <fcntl.h>

int main() {
    // create semaphore
    // 1 - unlocked
    sem_t *sem = sem_open("/posix_sem", O_CREAT, 0644, 1);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        return 1;
    }

    printf("Named POSIX semaphore initialized\n");

    // clsoe semaphore
    if (sem_close(sem) == -1) {
        perror("sem_close");
        return 1;
    }

    // remove semaphore
    // if (sem_unlink("/posix_sem") == -1) {
    //     perror("sem_unlink");
    //     return 1;
    // }

    return 0;
} */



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