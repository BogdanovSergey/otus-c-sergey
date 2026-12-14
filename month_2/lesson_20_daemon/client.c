#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <confuse.h>

int main(void) {
    //const char *unix_socket_path = "/tmp/my_unix_socket";

    // Reading config
	static char *unix_socket_path = NULL;
    cfg_opt_t opts[] = {
		CFG_SIMPLE_STR("unix_socket_path", &unix_socket_path),
		CFG_END()
	};
	cfg_t *cfg;
    cfg = cfg_init(opts, CFGF_IGNORE_UNKNOWN);
	if (cfg_parse(cfg, "fdaemon.conf") != CFG_SUCCESS){
        cfg_free(cfg);
        return EXIT_FAILURE;
    }

    if(unix_socket_path == NULL) {
        printf("config error\n");
        cfg_free(cfg);
        return EXIT_FAILURE;
    }


    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_un sa;
    memset(&sa, 0, sizeof(sa));
    sa.sun_family = AF_UNIX;
    strncpy(sa.sun_path, unix_socket_path, sizeof(sa.sun_path) - 1);

    if (connect(sock, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
        perror("connect");
        close(sock);
        return EXIT_FAILURE;
    }
    char msg[1024]; /* maximum message size */

    ssize_t n;
    ssize_t total = 0;
    for (;;) {
        n = read(sock, msg + total, sizeof(msg) - 1 - (size_t)total);
        if (n < 0) {
            if (errno == EINTR) continue; 
            perror("read");
            break;
        }
        if (n == 0) break; /* демон закрыл соединение */
        total += n;
    }
    msg[total] = '\0';
    printf("%s", msg);


    close(sock);
    return EXIT_SUCCESS;
}