//SystemV
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>

#define SHM_SIZE 4096

int main() {
    key_t key = ftok("/tmp", 'H');
    if (key == -1) {
        perror("ftok");
        return 1;
    }

    int shmid = shmget(key, SHM_SIZE, 0666);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    char *data = (char *)shmat(shmid, NULL, 0);
    if (data == (char *)-1) {
        perror("shmat");
        return 1;
    }

    printf("Read from shared memory: %s\n", data);

    if (shmdt(data) == -1) {
        perror("shmdt");
        return 1;
    }

    return 0;
}

// POSIX
/* #include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

int main() {
    const char *name = "/posix_shm";
    const size_t size = 4096;

    // open
    int fd = shm_open(name, O_RDONLY, 0600);
    if (fd == -1) {
        perror("shm_open");
        return 1;
    }

    // map to memory
    void *ptr = mmap(0, size, PROT_READ, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }

    // read data
    printf("Consumer read: '%s'\n", (char *)ptr);

    // unmap from meory
    if (munmap(ptr, size) == -1) {
        perror("munmap");
    }

    // close descriptor
    close(fd);

    return 0;
} */