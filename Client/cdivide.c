#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"



int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	int wret;
	int mqkey,psem;
	key_t key;
	struct sembuf sops;
	Result res;
	request c_req;
	c_req.cpid=getpid();
	c_req.opr1=300;
	c_req.opr2=300;
	c_req.oper='/';
#ifdef DEBUG
	printf("%s trying to open fifo for writing\n",__FILE__);
#endif
	int fd=open("../serverfifo",O_WRONLY);
	if(fd==-1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s fifo opned for writing\n",__FILE__);
#endif
//	key = ftok(shmId,55);
	 key = 77; 
        psem=semget(key,4,0666|IPC_CREAT);
        if(psem==-1)
        {
                perror("semget");
                exit(EXIT_FAILURE);
        }
#ifdef DEBUG
        printf("%s SemaPhore Connected in Client\n",__FILE__);
#endif
	sops.sem_num = 0;
        sops.sem_op = -1;  
        sops.sem_flg = SEM_UNDO;
        if(semop(psem,&sops,1)==-1)
        {
                perror("semop");
                exit(EXIT_FAILURE);
        }


#ifdef DEBUG
	printf("%s trying to write in fifo\n",__FILE__);
#endif
	wret=write(fd,&c_req,sizeof(request));
	if(wret==-1)
	{
		perror("write");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s %d bytes  wrote in fifo\n",__FILE__,wret);
#endif
	sops.sem_num = 0;
        sops.sem_op = 1;  
        sops.sem_flg = SEM_UNDO;
        if(semop(psem,&sops,1)==-1)
        {
                perror("semop");
                exit(EXIT_FAILURE);
        }

//	key = ftok(msgId,55);
	key = 55;
	mqkey=msgget(key,0666|IPC_CREAT);
	if(mqkey<0)
	{
		perror("msgget");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s mqkey done in client\n",__FILE__);
#endif
	sleep(1);
	int ret;
	ret=msgrcv(mqkey,&res,sizeof(float),0,0);
	if(ret ==-1 )
	{
		perror("msgrcv");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s mqkey done in client\n",__FILE__);
#endif
#ifdef DEBUG
	printf("%s read result %.2f in client using msgque\n",__FILE__,res.result);
#endif
	
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;

}
