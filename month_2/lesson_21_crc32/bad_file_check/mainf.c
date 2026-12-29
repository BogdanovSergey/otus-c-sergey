#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define N 4

uint32_t crc32_table[256];
void crc32_init_table(void);
uint32_t crc32_compute(uint32_t crc, const uint8_t *data, size_t len);

int main() {
    
    unsigned char buff[N];
    
    crc32_init_table();

    FILE * fd = fopen("./dummyR.bin", "r");
    if(fd == NULL) {
        printf("opn bad\n");
        return EXIT_FAILURE;
    }
    size_t n;
    uint32_t crc = 0xFFFFFFFFu;

    while ((n = fread(buff, 1, sizeof buff, fd)) > 0) {

        //printf("read: %s\n", buff);
        //for (size_t i = 0; i < N; i++) {
            //fwrite(buff, 1, N, stdout);
        //}
        crc = crc32_compute(crc, buff, n);

    }
    // if (ret != countof(buffer)) {
    //            fprintf(stderr, "fread() failed: %zu\n", ret);
    //            exit(EXIT_FAILURE);
    //        }

    printf("%08x\n", crc ^ 0xFFFFFFFFu);

    fclose(fd);

}


void crc32_init_table(void) {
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

uint32_t crc32_compute(uint32_t crc, const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++)
        crc = crc32_table[(crc ^ data[i]) & 0xFFu] ^ (crc >> 8);
    return crc;
}


