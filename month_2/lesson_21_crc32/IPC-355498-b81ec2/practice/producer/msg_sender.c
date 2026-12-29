//SystemV
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT 128

struct message {
    long mtype;
    char mtext[MAX_TEXT];
};

void change_queue_mode(int qid, char* mode)
{
  struct msqid_ds myqueue_ds;

  // Get current info 
  msgctl(qid, IPC_STAT, &myqueue_ds);
  // Convert and load the mode 
  sscanf(mode, "%ho", (short unsigned*)&myqueue_ds.msg_perm.mode);
  // Update the mode 
  msgctl(qid, IPC_SET, &myqueue_ds);
}

int main() {
    key_t key = ftok("/tmp", 'Q');
    if (key == -1) {
        perror("ftok");
        return 1;
    }

    int msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        return 1;
    }

    
    for (int i = 0; i < 10; i++) {
       struct message msg;
       msg.mtype = 2;
       snprintf(msg.mtext, sizeof(msg.mtext), "Hello from sender %d", i);
    
       if (msgsnd(msqid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
           perror("msgsnd");
           return 1;
      }
    
       printf("Sent: %s\n", msg.mtext);
    }

    change_queue_mode(msqid, "660");

    //close queue
    if (msqid != -1) {
        msgctl(msqid, IPC_RMID, NULL);
    }
    return 0;
}

//POSIX
//ls /dev/mqueue
//cat /dev/mqueue/test_queue
//prio [0:MQ_PRIO_MAX]
//MQ_PRIO_MAX — max priority in system
// 0 - min priority in system
//mq_receive() always return old msg with high priority (FIFO)
/* #include <stdio.h>
#include <string.h>
#include <mqueue.h>
#include <sys/stat.h>

#define QUEUE_NAME "/test_queue"
#define MAX_MSG_SIZE 256
#define MAX_MSG_COUNT 10

int main() {

    struct mq_attr attr;
    attr.mq_maxmsg  = MAX_MSG_COUNT;
    attr.mq_msgsize = MAX_MSG_SIZE;
    attr.mq_flags   = 0;

    mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_WRONLY, 0600, &attr);
    if (mq == (mqd_t)-1) {
        perror("mq_open");
        return 1;
    }

    char text[] = "Hello from POSIX MQ";
    if (mq_send(mq, text, strlen(text) + 1, 1) == -1) {
        perror("mq_send");
        mq_close(mq);
        return 1;
    }

    //mq_unlink(QUEUE_NAME);

    mq_close(mq);
    return 0;
} */