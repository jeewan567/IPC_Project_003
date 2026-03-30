#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"


int main(int argc, char *argv[])
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	
	//infra s_infra;
	int rfd,smkey;
	request req;
	Result *res;
	void* smptr;
	if(argc!=2)
	{
		printf("ERROR: pipe file Descriptor Require\n");
		exit(EXIT_FAILURE);
	}
	
	
	int rd=atoi(argv[1]);
	rfd=read(rd,&req,sizeof(request));
	if(rfd<0)
	{
		perror("read");
		exit(EXIT_FAILURE);
	}
	printf("%s Vendor read %d  bytes data through pipe\n",__FILE__,rfd);
/*
#ifdef DEBUG
	printf("pid:%d\n",req.cpid);
	printf("opr1:%d\n",req.opr1);
	printf("opr2:%d\n",req.opr2);
	printf("oper:%c\n",req.oper);
#endif
*/
	//key_t key=ftok(shmId,66);
	key_t key=66;
        smkey=shmget(key,sizeof(Result),0666|IPC_CREAT);
        if(smkey < 0)
        {
                perror("shmget");
		exit(EXIT_FAILURE);
        }
#ifdef DEBUG
	printf("%s shared memory created in vendor\n",__FILE__);
#endif
	smptr=NULL;
	smptr=shmat(smkey,smptr,SHM_RND);
	if(!smptr)
	{
		perror("shmat");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
	printf("%s shared memory attched in vendor\n",__FILE__);
#endif
/*
	res=(Result*)malloc(sizeof(float));
	if(!res)
	{
		perror("malloc");
		exit(EXIT_FAILURE);
	}
*/
	res=(Result*)smptr;
	if(req.oper=='/')
	{
		res->cpid=req.cpid;
		res->result=req.opr1/req.opr2;
	}
/*
#ifdef DEBUG
	printf("%s result:%f\n",__FILE__,res->result);
#endif
*/

#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;

}
