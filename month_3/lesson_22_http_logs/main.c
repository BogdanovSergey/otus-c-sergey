#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <dirent.h>
#include <string.h>


char *income_dir;
int income_pcount;

void exit_with_message(const char *args, ...);
int get_file_list(const char *path, char *file_list[], int files_max);

int main(int argc, char *argv[]) {
    // 
    // ОК - Подготовить файлы
    // OK - ф-я получения файлов в директории
    // Брать на входе директорию, кол-во pthreads и просто создавать их. Выход.
        
    // общее количество отданных байт
    // 10 самых "тяжёлых" по трафику URL'ов
    // 10 наиболее часто встречающихся Referer'ов.
    // 83.149.9.216 - - [17/May/2015:10:05:03 +0000] "GET /presentations/logstash-monitorama-2013/images/kibana-search.png HTTP/1.1" 200 203023 "http://semicomplete.com/presentations/logstash-monitorama-2013/" "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_9_1) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/32.0.1700.77 Safari/537.36"


//printf("dddd: %s %d<00000>\n", argv[2], atoi(argv[2]));


    if(argc != 3) {
        exit_with_message("Usage: %s <directory> <threadscount>\n", argv[0]);
    }
    income_dir = argv[1];
    income_pcount = atoi(argv[2]);

    printf("dir: %s, threads: %d\n", income_dir, income_pcount);

    char *file_list[1024];
    int files_count = 0;
    files_count = get_file_list(income_dir, file_list, sizeof(file_list) / sizeof(file_list[0]));
    



    for(int i=0; i<files_count; i++) {
        printf("f: %s\n", file_list[i]);
    }






    
    for (int i = 0; i < files_count; i++) free(file_list[i]);
    return EXIT_SUCCESS;
}


int get_file_list(const char *path, char *file_list[], const int files_max) {
    DIR *dir;
    struct dirent *entry;
    int count = 0;
    dir = opendir(path);
    if (dir == NULL) {
        perror("opendir");
        exit(EXIT_FAILURE);
    }
    while((entry = readdir(dir)) != NULL && count<files_max) {
        if(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;
        char fpath[1024] = "";
        strcat(fpath, path);
        strcat(fpath, entry->d_name);
        file_list[count] = strdup(fpath);
        count++;
    }
    closedir(dir);
    return count;
}



void exit_with_message(const char *args, ...) {
    va_list ap;
    va_start(ap, args);
    vfprintf(stderr, args, ap);
    va_end(ap);
    
    exit(EXIT_FAILURE);
}
