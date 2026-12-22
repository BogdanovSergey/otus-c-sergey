// SystemV
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_TEXT 128

struct message {
    long mtype;
    char mtext[MAX_TEXT];
};

int main() {
    key_t key = ftok("/tmp", 'Q');
    if (key == -1) {
        perror("ftok");
        return 1;
    }

    printf("Key %x\n", key);

    int msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        return 1;
    }

    struct message msg;
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 2, 0) == -1) {
        perror("msgrcv");
        return 1;
    }

    printf("Received: %s\n", msg.mtext);
    return 0;
}

//POSIX
// Queue live as object at /dev/mqueue and delete after call mq_unlink(...).
/* #include <stdio.h>
#include <mqueue.h>

#define QUEUE_NAME "/test_queue"
#define MAX_MSG_SIZE 256

int main() {
    mqd_t mq = mq_open(QUEUE_NAME, O_RDONLY);
    if (mq == (mqd_t)-1) {
        perror("mq_open");
        return 1;
    }

    char buf[MAX_MSG_SIZE];
    unsigned int prio;
    ssize_t len = mq_receive(mq, buf, MAX_MSG_SIZE, &prio);
    if (len == -1) {
        perror("mq_receive");
        mq_close(mq);
        return 1;
    }

    printf("Received: %s (prio=%u)\n", buf, prio);

    mq_close(mq);
    mq_unlink(QUEUE_NAME);

    return 0;
} */