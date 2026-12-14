#define _GNU_SOURCE /* -std=c11 прячет все POSIX-расширения, а нам нужен CLOCK_REALTIME*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/un.h> /* Structure describing the address of an AF_LOCAL */
#include <sys/types.h>
#include <errno.h> /* Для проверки на EADDRINUSE */
#include <sys/socket.h> /* Unix socket */
#include <unistd.h> /* dup2 STDERR_FILENO */
#include <string.h>
#include <confuse.h> /* libConfuse for reading config */
#include <sys/stat.h>
#include <signal.h> /* ignore closed client socket */
#include <time.h> /* system-wide realtime clock */
#include <syslog.h>
#include <fcntl.h>

char logmsg[200];
char timeBuf[64];
const char * logFile = "./fdaemon.log";
const char * confFile = "./fdaemon.conf";

void write_log(char * msg);
long long int read_file(char * path);
void get_timestamp(char *buf, size_t buf_size);


int main(void) {
    int sock;
    struct sockaddr_un sa;
    
    pid_t pid;
    pid = fork();
    if (pid < 0) {
        perror("fork");
        printf("Ошибка fork()!\n");
        return EXIT_FAILURE;
    }
    
    if (pid > 0) {
        /* Мы в родительском процессе */
        snprintf(logmsg, sizeof(logmsg), "Started child daemon with PID: %d", (int)pid);
        write_log(logmsg);
        
        if (strlen(logmsg) + 1 < sizeof(logmsg)) {
            strcat(logmsg, "\n");
            fputs(logmsg, stdout);
        }
        exit(0); /* Родитель умирает! */
        /* Теперь ребенок становится сиротой и его усыновляет init (PID 1) */
    }
    /* Теперь мы в дочернем процессе (будущий демон) */
    
    /* ШАГ 2: Становимся лидером новой сессии */
    if (setsid() < 0) {
        perror("setsid");
        return EXIT_FAILURE;
    }
    /* Теперь мы полностью отвязаны от терминала! */
    
    /* ШАГ 3: Меняем рабочую директорию на корень */
    /* Чтобы не держать смонтированные файловые системы */
    /* chdir("/"); */
    
    /* ШАГ 4: Сбрасываем маску прав доступа */
    umask(0);
    
    /* ШАГ 5: Закрываем стандартные дескрипторы */

    int fd = open(logFile, O_WRONLY | O_APPEND | O_CREAT, 0644);
    if (fd < 0) {
        perror("open_log");
        return EXIT_FAILURE;
    }
    dup2(fd, STDOUT_FILENO);
    dup2(fd, STDERR_FILENO);
    if (fd > 2) close(fd);

    /* SIG_IGN - ignore closed socket */
    signal(SIGPIPE, SIG_IGN);


    /* Reading config */
	static char *unix_socket_path = NULL;
    static char *file_to_read = NULL;
    cfg_opt_t opts[] = {
		CFG_SIMPLE_STR("unix_socket_path", &unix_socket_path),
		CFG_SIMPLE_STR("file_to_read", &file_to_read),
		CFG_END()
	};

	cfg_t *cfg;
    cfg = cfg_init(opts, 0);
	if (cfg_parse(cfg, confFile) != CFG_SUCCESS){
        cfg_free(cfg);
        perror(confFile);
        return EXIT_FAILURE;
    }

    /* Создаём сокет домена AF_UNIX */
    sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    if(unix_socket_path == NULL ||
       file_to_read == NULL) {
        write_log("config error: unix_socket_path/file_to_read not set\n");
        cfg_free(cfg);
        close(sock);
        return EXIT_FAILURE;
    }


    memset(&sa, 0, sizeof(sa));
    sa.sun_family = AF_UNIX;
    strncpy(sa.sun_path, unix_socket_path, sizeof(sa.sun_path) - 1);

    /* Привязываем сокет к адресу */
    unlink(unix_socket_path);
    if (bind(sock, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
        perror("bind"); 
        if (errno == EADDRINUSE) {
            unlink(unix_socket_path);
        }
        printf("...unlinked %s\n", unix_socket_path);
        return EXIT_FAILURE;
    }

    int backlog = 1;
    if (listen(sock, backlog) < 0) {
        perror("listen");
        close(sock);
        unlink(unix_socket_path);
        return EXIT_FAILURE;
    }

    for (;;) {
        write_log("Waiting connection...");

        socklen_t len = sizeof(sa);
        int client = accept(sock, (struct sockaddr *)&sa, &len);
        if (client < 0) {
            perror("accept");
            return EXIT_FAILURE;

        } else {
            write_log("New client connected...");
        }
        /* read/write через client */


        char msg[256];
        long long int size = read_file(file_to_read);
        if(size < 0) {
            snprintf(msg, sizeof(msg), "File %s is absent\n", file_to_read);
        } else {
            snprintf(msg, sizeof(msg), "File %s is %lld bytes\n", file_to_read, (long long) size);
        }
        

        ssize_t n = write(client, msg, strlen(msg));

        if (n < 0) {
            perror("write");
        }


        write_log("Connected closed");
        close(client);

    
    }

    return EXIT_SUCCESS;
}


long long int read_file(char * path) {
    snprintf(logmsg, sizeof(logmsg), "Reading file: %s", path);
    write_log(logmsg);

    struct stat st;
    if (stat(path, &st) < 0) {
        perror("stat");
        return -1;
    }
    return st.st_size;
}


void write_log(char * msg) {
    FILE *f = fopen(logFile, "a");
    if(f == NULL) {
        perror("fopen");
        return;
    }
    get_timestamp(timeBuf, sizeof(timeBuf));
    fprintf(f, "[%s] %s\n", timeBuf, msg);
    fclose(f);
}


void get_timestamp(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) return;
    buf[0] = '\0';

    struct timespec ts;
    if (clock_gettime(CLOCK_REALTIME, &ts) != 0) {
        return;
    }
    struct tm tm_info;
    if (localtime_r(&ts.tv_sec, &tm_info) == NULL) {
        return;
    }
    size_t len = strftime(buf, buf_size, "%Y-%m-%d %H:%M:%S", &tm_info);
    if (len == 0) {
        return;
    }
    if (len + 4 < buf_size) {
        snprintf(buf + len, buf_size - len, ".%03ld", ts.tv_nsec / 1000000);
    }
}
