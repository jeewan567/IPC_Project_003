#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"



void* myfunction(void *arg)
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	pid_t fret;
	char buff[4];
	infra *c_infra;
	request c_req;
	int rfd,wret;
	c_infra=(void*)arg;
#ifdef DEBUG
	printf("%s going to open fifo\n",__FILE__);
#endif
	int fd = open(c_infra->fifoname,O_RDONLY);
	if(fd==-1)
	{
		perror("open");
		(*afp[0])((void*)"failure");
	}
#ifdef DEBUG
	printf("%s opened fifo:%d\n",__FILE__,fd);
#endif
#ifdef DEBUG
	printf("%s opeing fifo for reading\n",__FILE__);
#endif
	rfd=read(fd,&c_req,sizeof(c_req));
	if(rfd==-1)
	{
		perror("read");
		(*afp[0])((void*)"failure");
	}
	if(rfd==0)
	{
		return 0;
	}	
#ifdef DEBUG
	printf("%s %d bytes read in fifo\n",__FILE__,rfd);
#endif
	
	if(sem_post(&c_infra->tesem)==-1)
	{
		perror("sem_post");
		(*afp[0])((void*)"failure");
	}
	
	fret=fork();
	switch(fret)
	{
		case -1:
			perror("fork");
			(*afp[0])((void*)"failure");
			break;

		case 0:
			sleep(2);
			printf("Welcome in Child\n");
			printf("read fd:%d\n",c_infra->pipefd[0]);
			sprintf(buff,"%d\n",c_infra->pipefd[0]);
			switch(c_req.oper)
			{
	
				case '+':
					printf("Welcome in adder:%c\n",c_req.oper);
					execl("../vadder","vadder",buff,NULL);
					break;

				case '-':
					printf("Welcome in Sub:%c\n",c_req.oper);
					execl("../vsub","vsub",buff,NULL);
					break;

				case '*':
					printf("Welcome in Multiply:%c\n",c_req.oper);
					execl("../vmulti","vmulti",buff,NULL);
					break;
		
				case '/':
					printf("Welcome in devide:%c\n",c_req.oper);
					execl("../vdivide","vdivide",buff,NULL);
					break;

				case '%':
					printf("Welcome in modules:%c\n",c_req.oper);
					execl("../vmodule","vmodule",buff,NULL);
					break;

				default:
					printf("invalid argument:%c\n",c_req.oper);
					break;
	      		}
			break;	

		default:
			printf("welcome in Parent\n");
			wret=write(c_infra->pipefd[1],&c_req,sizeof(request));
			if(wret<0)
			{
				perror("write");
				(*afp[0])((void*)"failure");
			}
			printf("Parent wrote %d bytes\n",wret);
			break;
			
	}
	sleep(10);
		
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;

}
