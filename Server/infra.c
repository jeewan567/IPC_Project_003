#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"
#include"data.h"


void* infra_server(void*)
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	infra *s_infra;
	s_infra = (infra*)malloc(sizeof(infra));
	if(!s_infra)
	{
		perror("malloc");
		(*afp[0])((void*)"failure");
	}

	s_infra->pipefd=(int*)malloc(sizeof(int)*2);
	if(!s_infra->pipefd)
	{
		perror("malloc");
		free(s_infra);
		(*afp[0])((void*)"failure");
	}

	s_infra->fifoname=(char*)malloc(sizeof(char)*20);
	if(!s_infra->fifoname)
	{
		perror("malloc");
		free(s_infra->pipefd);
		free(s_infra);
		(*afp[0])((void*)"failure");
	}

	if(pipe(s_infra->pipefd)==-1)
	{
		perror("pipe");
		free(s_infra->fifoname);
		free(s_infra->pipefd);
		free(s_infra);
		(*afp[1])((void*)"failure");
	}
#ifdef DEBUG
	printf("%s pipe created\n",__FILE__);
#endif
	memset(s_infra->fifoname,'\0',20);
	strcpy(s_infra->fifoname,"../serverfifo");
	unlink(s_infra->fifoname);
	if(mkfifo(s_infra->fifoname,0666)==-1)
	{
		perror("mkfifo");
		close(s_infra->pipefd[0]);
		close(s_infra->pipefd[1]);
		free(s_infra->fifoname);
		free(s_infra->pipefd);
		free(s_infra);
		(*afp[1])((void*)"failure");
	}
#ifdef DEBUG
	printf("%s fifo created\n",__FILE__);
#endif
	//key_t key = ftok(msgId,55);
	key_t key = 55;
	s_infra->MSGQ=msgget(key,0666|IPC_CREAT);
	if(s_infra->MSGQ < 0)
	{
		perror("msgget");
		close(s_infra->pipefd[0]);
		close(s_infra->pipefd[1]);
		free(s_infra->fifoname);
		free(s_infra->pipefd);
		free(s_infra);
		(*afp[1])((void*)"failure");
	}	
#ifdef DEBUG
	printf("%s message Queue is Creted\n",__FILE__);
#endif
	//key=ftok(shmId,66);
	key=66;
	s_infra->SHMQ=shmget(key,sizeof(Result),0666|IPC_CREAT);
	if(s_infra->SHMQ < 0)
	{
		perror("shmget");
		close(s_infra->pipefd[0]);
		close(s_infra->pipefd[1]);
		free(s_infra->fifoname);
		free(s_infra->pipefd);
		free(s_infra);
	}
#ifdef DEBUG
	printf("%s shared memory is Creted\n",__FILE__);
#endif
	s_infra->mret=NULL;
	s_infra->mret=shmat(s_infra->SHMQ,s_infra->mret,SHM_RND);
	if(!s_infra->mret)
	{
		perror("shmat");
		close(s_infra->pipefd[0]);
		close(s_infra->pipefd[1]);
		free(s_infra->fifoname);
		free(s_infra->pipefd);
		free(s_infra);
		(*afp[1])((void*)"failure");
	}
#ifdef DEBUG
	printf("%s shared memory is attached\n",__FILE__);
#endif
	//key = ftok(shmId,77);
	key = 77;
	s_infra->psem=semget(key,4,0666|IPC_CREAT);
	if(s_infra->psem==-1)
	{
		perror("semget");
		close(s_infra->pipefd[0]);
		close(s_infra->pipefd[1]);
		free(s_infra->fifoname);
		free(s_infra->pipefd);
		free(s_infra);
		(*afp[1])((void*)"failure");
	}
#ifdef DEBUG
	printf("%s SemaPhore Created\n",__FILE__);
#endif
	int i;
	for(i =0;i<4;i++)
	{
		sun[i].val=1;
		if(semctl(s_infra->psem,i,SETVAL,sun[i])==-1)
		{
			perror("semctl");
			(*afp[1])((void*)"failure");
		}
	}
#ifdef DEBUG
	printf("%s SemaPhore Initilized\n",__FILE__);
#endif
	if(sem_init(&s_infra->tesem,0,1)==-1)
	{
		perror("sem_init");
			(*afp[1])((void*)"failure");
	}
#ifdef DEBUG
	printf("%s Thread Semaphore Created\n",__FILE__);
#endif
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return (void*)s_infra;

}
