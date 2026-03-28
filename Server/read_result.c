#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"


void* read_result(void* arg)
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	//int smkey;
	Result *res;
	//void* smptr;
	infra *inf;
	inf=(infra*)arg;
/*	
	key_t key=ftok(shmId,66);
        smkey=shmget(key,sizeof(Result),0666|IPC_CREAT);
        if(smkey < 0)
        {
                perror("shmget");
                exit(EXIT_FAILURE);
        }
#ifdef DEBUG
        printf("%s shared memory created in read_result\n",__FILE__);
#endif
        smptr=NULL;
        smptr=shmat(smkey,smptr,SHM_RND);
        if(!smptr)
        {
		perror("shmat");
                exit(EXIT_FAILURE);
        }
#ifdef DEBUG
        printf("%s shared memory attched in read_result\n",__FILE__);
#endif
	sleep(10);
*/
	sleep(10);
	res=(Result*)inf->mret;

#ifdef DEBUG
        printf("%s result in read_request:%f\n",__FILE__,res->result);

#endif


	if(msgsnd(inf->MSGQ,res,sizeof(float),0)==-1)
	{
		perror("msgsnd");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
        printf("%s msg send data successfully using msgsnd\n",__FILE__);
#endif
	return 0;
}
/*
	int mqkey=msgget(key,0666|IPC_CREAT);
        if(mqkey<0)
        {
                perror("msgget");
                exit(EXIT_FAILURE);
        }

#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;

}
*/
