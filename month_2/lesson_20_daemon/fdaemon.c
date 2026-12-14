#include <stdio.h>
#include <stdlib.h>
#include <sys/un.h>
#include <sys/types.h>
#include <errno.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <confuse.h>
#include <sys/stat.h>
#include <signal.h>

#include <syslog.h>
#include <fcntl.h>

long long int read_file(char * path) {
    printf("Reading file: %s\n", path);
    struct stat st;
    if (stat(path, &st) < 0) {
        perror("stat");
        return -1;
    }
    return st.st_size;
}


int main(void) {
    int sock;
    struct sockaddr_un sa;
    
    pid_t pid;
    pid = fork();
    if (pid < 0) {
        printf("Ошибка fork()!\n");
        return EXIT_FAILURE;
    }
    if (pid > 0) {
        // Мы в родительском процессе
        printf("Родитель завершается. PID ребенка: %d\n", pid);
        exit(0);  // Родитель умирает!
        //return EXIT_SUCCESS;
        // Теперь ребенок становится сиротой и его усыновляет init (PID 1)
    }

    // Теперь мы в дочернем процессе (будущий демон)
    
    // ШАГ 2: Становимся лидером новой сессии
    if (setsid() < 0) {
        perror("setsid");
        return EXIT_FAILURE;
    }
    // Теперь мы полностью отвязаны от терминала!
    
    // ШАГ 3: Меняем рабочую директорию на корень
    // Чтобы не держать смонтированные файловые системы
    //chdir("/");
    
    // ШАГ 4: Сбрасываем маску прав доступа
    //umask(0);
    
    // ШАГ 5: Закрываем стандартные дескрипторы
    // stdin, stdout, stderr больше не нужны демону
    //close(0);  // stdin
    //close(1);  // stdout  
    //close(2);  // stderr
    
    // Теперь мы настоящий демон!
    
printf("Теперь мы настоящий демон!");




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
	if (cfg_parse(cfg, "fdaemon.conf") != CFG_SUCCESS){
        cfg_free(cfg);
        return EXIT_FAILURE;
    }
		
	//printf("file_to_read: %s\n", file_to_read);

    /* Создаём сокет домена AF_UNIX */
    sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock < 0) {
        return EXIT_FAILURE;
    }

    if(unix_socket_path == NULL ||
       file_to_read == NULL) {
        printf("config error\n");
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
        printf("Waiting connection...\n");
        socklen_t len = sizeof(sa);
        int client = accept(sock, (struct sockaddr *)&sa, &len);
        if (client < 0) {
            perror("accept");
            return EXIT_FAILURE;

        } else {
            printf("New client connected...\n");
        }
        /* read/write через client */

        //ssize_t bytes = recvfrom(sock, buf, sizeof(buf), 0, &rcvr_name, &namelen);


        //printf("rw\n");
        

        char msg[256];
        long long int size = read_file(file_to_read);
        snprintf(msg, sizeof(msg), "File %s is %lld bytes\n", file_to_read, (long long) size);
        

        
// snprintf(msg, sizeof(msg), "File %s is %lld bytes %s\n", path, size);

        //printf("File %s is %lld bytes\n", file_to_read, size);

        //printf(msg);

        ssize_t n = write(client, msg, strlen(msg));

        if (n < 0) {
            perror("write");
        }


        printf("Connected closed\n\n");
        close(client);

        
    
    }

    
    

    return EXIT_SUCCESS;
}
