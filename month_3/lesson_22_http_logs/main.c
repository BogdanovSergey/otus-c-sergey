#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>


char *income_dir;
int income_pcount;

void exit_with_message(const char *args, ...);

int main(int argc, char *argv[]) {
    // 
    // ОК - Подготовить файлы

    // Брать на входе директорию, кол-во pthreads и просто создавать их. Выход.
    // ф-я получения файлов в директории
    // общее количество отданных байт
    // 10 самых "тяжёлых" по трафику URL'ов
    // 10 наиболее часто встречающихся Referer'ов.
    // 83.149.9.216 - - [17/May/2015:10:05:03 +0000] "GET /presentations/logstash-monitorama-2013/images/kibana-search.png HTTP/1.1" 200 203023 "http://semicomplete.com/presentations/logstash-monitorama-2013/" "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_9_1) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/32.0.1700.77 Safari/537.36"


//printf("dddd: %s %d<00000>\n", argv[2], atoi(argv[2]));

    test(1,2,3);


    if(argc != 3) {
        exit_with_message("Usage: %s <directory> <threadscount>\n", argv[0]);
    }
    income_dir = argv[1];
    income_pcount = atoi(argv[2]);

    printf("dir: %s, threads: %d\n", income_dir, income_pcount);




    return EXIT_SUCCESS;
}

void test(int ivars, ...) {
    va_list args;
    va_start(args, ivars);

    va_end(args);
}

void exit_with_message(const char *args, ...) {
    va_list ap;
    va_start(ap, args);
    vfprintf(stderr, args, ap);
    va_end(ap);
    
    exit(EXIT_FAILURE);
}
