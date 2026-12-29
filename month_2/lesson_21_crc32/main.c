#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

static uint32_t crc32_table[256];
static void crc32_init_table(void);
static uint32_t crc32_compute(const uint8_t *data, size_t len);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argc > 0 ? argv[0] : "crc32");
        return EXIT_FAILURE;
    }

    crc32_init_table();

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "Cannot open '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }

    struct stat st;
    fstat(fd, &st);
    size_t file_size = (size_t)st.st_size;


    void *mapped = mmap(NULL, file_size, PROT_READ, MAP_PRIVATE, fd, 0);
    uint32_t crc = crc32_compute((const uint8_t *)mapped, file_size);

    printf("%08x\n", crc);

    
    munmap(mapped, file_size);
    close(fd);
    return EXIT_SUCCESS;
}

static void crc32_init_table(void) {
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t crc = i;
        for (int j = 0; j < 8; j++) {
            if (crc & 1u)
                crc = (crc >> 1) ^ 0xEDB88320u;
            else
                crc >>= 1;
        }
        crc32_table[i] = crc;
    }
}

static uint32_t crc32_compute(const uint8_t *data, size_t len) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; i++)
        crc = crc32_table[(crc ^ data[i]) & 0xFFu] ^ (crc >> 8);
    return crc ^ 0xFFFFFFFFu;
}
