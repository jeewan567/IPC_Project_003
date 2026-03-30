typedef struct Infra
{
        int *pipefd;
        char *fifoname;
        int MSGQ;
        int SHMQ;
        int psem;
        sem_t tesem;
        void* mret;    


}infra;

typedef struct Request
{
	pid_t cpid;
	int opr1;
	int opr2;
	char oper;
	
}request;

typedef struct result
{
	pid_t cpid;
	long mttype;
	float result;
	
}Result;

union semun{
               int              val;    /* Value for SETVAL */
               struct semid_ds *buf;    /* Buffer for IPC_STAT, IPC_SET */
               unsigned short  *array;  /* Array for GETALL, SETALL */
               struct seminfo  *__buf;  /* Buffer for IPC_INFO
                                           (Linux-specific) */
           };

