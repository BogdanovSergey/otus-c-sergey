# Разделяемая память

[Межпроцессовые коммуникации LINUX](https://www.opennet.ru/docs/RUS/lpg/node6.html)

[Знакомство с межпроцессным взаимодействием на Linux](https://habr.com/ru/post/122108)

[Ускоряем передачу данных в localhost](https://habr.com/ru/post/320508)

## XSI IPC

* очереди сообщений
* семафоры
* разделяемая память

[ftok(3)](https://man7.org/linux/man-pages/man3/ftok.3.html)

```c
#include <sys/types.h>

typedef int key_t;

#include <sys/ipc.h>

key_t ftok(const char* pathname, int id);
```

[ipcs(1)](https://man7.org/linux/man-pages/man1/ipcs.1.html)

```sh
$ ipcs
$ ipcs -p
```

[ipc(5)](https://linux.die.net/man/5/ipc)

```c
#include <sys/ipc.h>

struct ipc_perm {
    uid_t          cuid;   /* creator user ID */
    gid_t          cgid;   /* creator group ID */
    uid_t          uid;    /* owner user ID */
    gid_t          gid;    /* owner group ID */
    unsigned short mode;   /* r/w permissions */
    /* ... */
};
```

### Ограничения

```sh
$ ipcs -l  # Linux
$ ipcs -T  # BSD, MacOS
```

* Привязаны к системе в целом, а не к конкретному процессу и не имеют счетчика ссылок.
* Не имеют имен в файловой системе и не используют файловые дескрипторы.

### Очереди сообщений

[msgget(2)](https://man7.org/linux/man-pages/man2/msgget.2.html)

```c
#include <sys/msg.h>

int msgget(key_t key, int flag);

/* key */
IPC_PRIVATE;

/* flag */
IPC_CREAT;
IPC_EXCL;
```

[msgctl(2)](https://man7.org/linux/man-pages/man2/msgctl.2.html)

```c
#include <sys/msg.h>

int msgctl(int msqid, int cmd, struct msqid_ds* buf);

/* cmd */
IPC_STAT;
IPC_SET;
IPC_RMID;

/* buf */
struct msqid_ds {
  struct ipc_perm msg_perm;
  struct msg* msg_first;  /* first message on queue */
  struct msg* msg_last;   /* last message in queue */
  time_t msg_stime;       /* last msgsnd time */
  time_t msg_rtime;       /* last msgrcv time */
  time_t msg_ctime;       /* last change time */
  struct wait_queue* wwait;
  struct wait_queue* rwait;
  ushort msg_cbytes;
  ushort msg_qnum;
  ushort msg_qbytes;      /* max number of bytes on queue */
  ushort msg_lspid;       /* pid of last msgsnd */
  ushort msg_lrpid;       /* last receive pid */
};
```

[msgsnd(2)](https://linux.die.net/man/2/msgsnd)

```c
#include <sys/msg.h>

int msgsnd(int msqid, const void* ptr, size_t nbytes, int flag);

ssize_t msgrcv(int msqid, void* ptr, size_t nbytes, long type, int flag);

/* ptr */
struct msgbuf {
    long mtype;       /* message type, must be > 0 */
    char mtext[1];    /* message data */
};

#define MSGMAX 8192  /* max size of message (bytes) */
#define MSGMNB 65536 /* max size of queue (bytes) */


/* flag */
IPC_NOWAIT;
MSG_EXCEPT;
MSG_NOERROR;
```

---

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>


#define MAX_SEND_SIZE 80

struct mymsgbuf {
  long mtype;
  char mtext[MAX_SEND_SIZE];
};

void send_message(int qid, struct mymsgbuf* qbuf, long type, char* text)
{
  /* Send a message to the queue */
  printf("Sending a message...\n");
  qbuf->mtype = type;
  strcpy(qbuf->mtext, text);
  if ((msgsnd(qid, (struct msgbuf*)qbuf, strlen(qbuf->mtext)+1, 0)) == -1)
  {
     perror("msgsnd");
     exit(EXIT_FAILURE);
  }
}

void read_message(int qid, struct mymsgbuf* qbuf, long type)
{
  /* Read a message from the queue */
  printf("Reading a message...\n");
  qbuf->mtype = type;
  msgrcv(qid, (struct msgbuf*)qbuf, MAX_SEND_SIZE, type, 0);
  printf("Type: %ld Text: %s\n", qbuf->mtype, qbuf->mtext);
}

void remove_queue(int qid)
{
  /* Remove the queue */
  msgctl(qid, IPC_RMID, 0);
}

void change_queue_mode(int qid, char* mode)
{
  struct msqid_ds myqueue_ds;

  /* Get current info */
  msgctl(qid, IPC_STAT, &myqueue_ds);
  /* Convert and load the mode */
  sscanf(mode, "%ho", (short unsigned*)&myqueue_ds.msg_perm.mode);
  /* Update the mode */
  msgctl(qid, IPC_SET, &myqueue_ds);
}

void usage()
{
  fprintf(stderr, "msgtool - A utility for tinkering with msg queues\n");
  fprintf(stderr, "\nUSAGE: msgtool (s)end <type> <messagetext>\n");
  fprintf(stderr, "               (r)ecv <type>\n");
  fprintf(stderr, "               (d)elete\n");
  fprintf(stderr, "               (m)ode <octal mode>\n");
  exit(EXIT_FAILURE);
}

int main(int argc, char** argv)
{
  key_t key;
  int   msgqueue_id;
  struct mymsgbuf qbuf;

  if (argc == 1) usage();
  /* Create unique key via call to ftok() */
  key = ftok(".", 'm');
  /* Open the queue - create if necessary */
  if ((msgqueue_id = msgget(key, IPC_CREAT|0660)) == -1) {
     perror("msgget");
     return EXIT_FAILURE;
  }
  switch(tolower(argv[1][0]))
  {
    case 's': send_message(msgqueue_id, (struct mymsgbuf*)&qbuf,
                           atol(argv[2]), argv[3]);
              break;
    case 'r': read_message(msgqueue_id, &qbuf, atol(argv[2]));
              break;
    case 'd': remove_queue(msgqueue_id);
              break;
    case 'm': change_queue_mode(msgqueue_id, argv[2]);
              break;
    default: usage();
  }
  return EXIT_SUCCESS;
}
```

---

```sh
./msgtool  s   1 test
./msgtool  s   5 test
./msgtool  s   1 "This is a test"
./msgtool  r   1
./msgtool  d
./msgtool  m   660
```

### Семафоры

[ipc(5)](https://linux.die.net/man/5/ipc)


```c
struct semid_ds {
  struct ipc_perm sem_perm;
  time_t          sem_otime;  /* last semop time */
  time_t          sem_ctime;  /* last change time */
  struct sem*     sem_base;   /* ptr to first semaphore in array */
  struct wait_queue* eventn;
  struct wait_queue* eventz;
  struct sem_undo*     undo;  /* undo requests on this array */
  ushort          sem_nsems;  /* no. of semaphores in array */
};

struct sem {
  short   sempid;         /* pid of last operation */
  ushort  semval;         /* current value */
  ushort  semncnt;        /* num procs awaiting increase in semval */
  ushort  semzcnt;        /* num procs awaiting semval = 0 */
};
```

[semget(2)](https://man7.org/linux/man-pages/man2/semget.2.html)


```c
#include <sys/sem.h>

int semget(key_t key, int nsems, int flag);

#define SEMMSL 32000

/* key */
IPC_PRIVATE;

/* flag */
IPC_CREAT;
IPC_EXCL;
```

[semctl(2)](https://man7.org/linux/man-pages/man2/semctl.2.html)

[semop(2)](https://man7.org/linux/man-pages/man2/semop.2.html)

```c
#include <sys/sem.h>

int semctl(int semid, int semnum, int cmd, ... /* union semun arg */);

int semop(int semid, struct sembuf semoparray[], size_t nops);

union semun {
    int val; /* для SETVAL */
    struct semid_ds* buf; /* для IPC_STAT и IPC_SET */
    unsigned short* array; /* для GETALL и SETALL */
};

/* cmd */
IPC_STAT;
IPC_SET;
IPC_RMID;
GETVAL;
SETVAL;
GETPID;
GETNCNT;
GETZNCNT;
GETALL;
SETALL;

/* semoparray */
struct sembuf{
    unsigned short sem_num; /* количество семафоров в наборе */
                            /* (0, 1, ..., nsems1) */
    short sem_op; /* операция (<0, 0 или >0) */
    short sem_flg; /* IPC_NOWAIT, SEM_UNDO */
};
```

#### Семафоры POSIX

[sem_open(3)](https://man7.org/linux/man-pages/man3/sem_open.3.html)

```c
#include <semaphore.h>

sem_t* sem_open(const char* name, int flag
                /* , mode_t mode, unsigned int value */);

/* flag */
O_CREAT
O_EXCL
```

[sem_close(3)](https://man7.org/linux/man-pages/man3/sem_close.3.html)

```c
#include <semaphore.h>

int sem_close(sem_t* sem);
```

[sem_unlink(3)](https://man7.org/linux/man-pages/man3/sem_unlink.3.html)

```c
#include <semaphore.h>

int sem_unlink(const char* name);
```

[sem_wait(3)](https://man7.org/linux/man-pages/man3/sem_wait.3.html)

```c
#include <semaphore.h>

int sem_trywait(sem_t* sem);
int sem_wait(sem_t* sem);
```

[sem_post(3)](https://man7.org/linux/man-pages/man3/sem_post.3.html)

```c
#include <semaphore.h>

int sem_post(sem_t* sem);
```

[sem_getvalue(3)](https://man7.org/linux/man-pages/man3/sem_getvalue.3.html)

```c
#include <semaphore.h>

int sem_getvalue(sem_t* sem, int* valp);
```

### Разделяемая память

[ipc(5)](https://linux.die.net/man/5/ipc)

```c
struct shmid_ds {
    struct ipc_perm shm_perm;
    size_t          shm_segsz;   /* Size of segment (bytes) */
    time_t          shm_atime;   /* Last attach time */
    time_t          shm_dtime;   /* Last detach time */
    time_t          shm_ctime;   /* Creation time/time of last
                                    modification via shmctl() */
    pid_t           shm_cpid;    /* PID of creator */
    pid_t           shm_lpid;    /* PID of last shmat(2)/shmdt(2) */
    shmatt_t        shm_nattch;  /* No. of current attaches */
    /* ... */
};
```

[shmget(2)](https://man7.org/linux/man-pages/man2/shmget.2.html)

```c
#include <sys/shm.h>

int shmget(key_t key, size_t size, int flag);

/* key */
IPC_PRIVATE;

/* flag */
IPC_CREAT;
IPC_EXCL;
```

[shmctl(2)](https://man7.org/linux/man-pages/man2/shmctl.2.html)

```c
#include <sys/shm.h>

int shmctl(int shmid, int cmd, struct shmid_ds* buf);

/* cmd */
IPC_STAT;
IPC_SET;
IPC_RMID;
```

[shmat(3)](https://man7.org/linux/man-pages/man3/shmat.3p.html)

```c
#include <sys/shm.h>

void* shmat(int shmid, const void* addr, int flag);

int shmdt(void* addr);

/* flag */
SHM_RND;
SHM_RDONLY;
```

### /dev/shm

[shm_open(3)](https://man7.org/linux/man-pages/man3/shm_open.3.html)

> The POSIX shared memory object implementation on Linux makes use of a dedicated tmpfs(5) filesystem that is normally mounted under /dev/shm.

## mmap

[mmap - HandWiki](https://handwiki.org/wiki/Mmap)

![](map.png)

[mmap(2)](https://man7.org/linux/man-pages/man2/mmap.2.html)

```c
#include <sys/mman.h>

void* mmap(void* addr, size_t length, int prot, int flags,
           int fd, off_t offset);
int munmap(void* addr, size_t length);

/* prot */
PROT_EXEC;
PROT_READ;
PROT_WRITE;
PROT_NONE;

/* flags */
MAP_FIXED;
MAP_SHARED;
MAP_PRIVATE;

MAP_ANONYMOUS;
MAP_GROWSDOWN;
MAP_HUGETLB;
MAP_UNINITIALIZED;
```

* `SIGSEGV`
* `SIGBUS`

[mprotect(2)](https://man7.org/linux/man-pages/man2/mprotect.2.html)

```c
#include <sys/mman.h>

int mprotect(void* addr, size_t len, int prot);
```

[msync(2)](https://man7.org/linux/man-pages/man2/msync.2.html)

```c
#include <sys/mman.h>

int msync(void* addr, size_t length, int flags);

/* flags */
MS_ASYNC;
MS_SYNC;

MS_INVALIDATE;
```

[Using black magic to make a fast circular buffer](https://lo.calho.st/posts/black-magic-buffer), [перевод](https://habr.com/ru/company/otus/blog/557310)

[Share Hash Tables With Stable Key Hints Stored In Memory Mapped Files Between Arbitrary Processes](https://github.com/simonhf/sharedhashfile)

[SQLite Memory-Mapped I/O](https://sqlite.org/mmap.html)

[Are You Sure You Want to Use MMAP in Your Database Management System?](https://db.cs.cmu.edu/papers/2022/cidr2022-p13-crotty.pdf)

[Расследуем фантомные чтения с диска в Linux](https://habr.com/ru/companies/ruvds/articles/736538)

[Edge AI Just Got Faster](https://justine.lol/mmap)

### mmap /dev/zero

[/dev/zero - Wikipedia](https://en.wikipedia.org/wiki//dev/zero)

> /dev/zero was introduced in 1988 by SunOS-4.0 in order to allow a mappable BSS segment for shared libraries using anonymous memory. HP-UX 8.x introduced the MAP_ANONYMOUS flag for mmap(), which maps anonymous memory directly without a need to open /dev/zero. Since the late 1990s, MAP_ANONYMOUS or MAP_ANON are supported by most UNIX versions, removing the original purpose of /dev/zero.

* [Racket](https://github.com/racket/racket/blob/46a191df038244199f83f2bb1235beb8ca137f9a/racket/src/bc/sgc/sgc.c#L937-L961)
* [OpenJ9](https://github.com/eclipse/openj9/blob/8394cffecaf5ea67e60c837a3b8f27e8c7d5c290/runtime/libffi/dlmalloc.c#L1316-L1321)
* [sljit](https://github.com/zherczeg/sljit/blob/19309dc09600fa422c16c5453adc721f6a6e9c81/sljit_src/sljitUtils.c#L278)
* [boehm-gc](https://github.com/ivmai/bdwgc/blob/57b97be07c514fcc4b608b13768fd2bf637a5899/os_dep.c#L2193-L2208)

### madvise

[madvise(2)](https://man7.org/linux/man-pages/man2/madvise.2.html)

```c
#include <sys/mman.h>

int madvise(void* addr, size_t length, int advice);

MADV_NORMAL;
MADV_RANDOM;
MADV_SEQUENTIAL;
MADV_WILLNEED;
MADV_DONTNEED;

MADV_DONTFORK;
MADV_WIPEONFORK;
MADV_MERGEABLE;
MADV_HUGEPAGE;
MADV_DONTDUMP;
MADV_PAGEOUT;
```

[Взаимодействие с другими процессами](https://t.me/experimentalchill/146)

