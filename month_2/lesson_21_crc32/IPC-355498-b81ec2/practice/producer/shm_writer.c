//SystemV
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHM_SIZE 4096

int main() {
    key_t key = ftok("/tmp", 'H');
    if (key == -1) {
        perror("ftok");
        return 1;
    }

    int shmid = shmget(key, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    char *data = (char *)shmat(shmid, NULL, 0);
    if (data == (char *)-1) {
        perror("shmat");
        return 1;
    }

    strcpy(data, "Hello from shared memory");
    printf("Written to shared memory\n");

    if (shmdt(data) == -1) {
        perror("shmdt");
        return 1;
    }

    if (shmctl(shmid, IPC_RMID, 0) == -1) {
        perror("shmctl");
        return 1;
    }

    return 0;
}

// POSIX
// ls -l /dev/shm
// stat /dev/shm/posix_shm
// hexdump -C /dev/shm/posix_shm | head -n 1
/* #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

int main() {
    const char *name = "/posix_shm";
    const size_t size = 4096;

    // create/open
    int fd = shm_open(name, O_CREAT | O_RDWR, 0600);
    if (fd == -1) {
        perror("shm_open");
        return 1;
    }

    // set segment size
    if (ftruncate(fd, size) == -1) {
        perror("ftruncate");
        close(fd);
        return 1;
    }

    // map to memory
    void *ptr = mmap(0, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }

    // write data
    const char *msg = "Hello from producer2";
    strcpy((char *)ptr, msg);
    printf("Producer wrote: '%s'\n", (char *)ptr);

    // close descriptor
    close(fd);

    // delete shared memory object
    shm_unlink(name);

    return 0;
} */


// madvise
/* #include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#ifndef MADV_SEQUENTIAL
#define MADV_SEQUENTIAL 2
#endif

#ifndef MADV_DONTNEED
#define MADV_DONTNEED   4
#endif

int main() {
    const char *file = "data.bin";
    const size_t size = 8192 * 1024;  // 8 MB

    // create empty file
    int fd = open(file, O_CREAT | O_RDWR, 0644);
    if (fd == -1) { perror("open"); return 1; }

    // set size
    if (ftruncate(fd, size) == -1) { perror("ftruncate"); close(fd); return 1; }

    // map file to memory
    void *addr = mmap(0, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (addr == MAP_FAILED) { perror("mmap"); close(fd); return 1; }

    // optimeze to kernel - read that SEQUENTIAL (cache segments)
    if (madvise(addr, size, MADV_SEQUENTIAL) == -1) {
        perror("madvise MADV_SEQUENTIAL");
    }

    // do some actions
    char *data = addr;
    for (int i = 0; i < size; ++i) data[i] = 'X';

    // unload one half part of mem from cache (Resident Size)
    // cat /proc/<pid>/status | grep VmRSS
    printf("cat /proc/%d/status | grep VmRSS\n", getpid());

    size_t unused_size = 4096 * 1024;  // half part
    if (madvise((char *)addr + 4096 * 1024, unused_size, MADV_DONTNEED) == -1) {
       perror("madvise MADV_DONTNEED");
    }

    // show first byte
    printf("addr[0] = '%c'\n", data[0]);

    // wait write
    //msync(addr, size, MS_SYNC);

    // delete mapping
    munmap(addr, size);
    close(fd);

    return 0;
} */