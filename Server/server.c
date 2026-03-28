#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"

union semun sun[4];


int main()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	pthread_t tid;
	infra *inf;
	init();
	signal(SIGINT,(__sighandler_t)afp[3]);
	inf=(infra*)(*afp[1])(0);   //infra_server
	if(pthread_create(&tid,0,afp[4],(void*)inf)==-1)
	{
		perror("pthread_create");
		(*afp[0])((void*)"failure");
	}
	#ifdef DEBUG
		printf("%s pthread created in serverbefore while\n",__FILE__);
	#endif
	while(1)
	{
		if(sem_wait(&inf->tesem)==-1)
		{
			perror("sem_wait");
			(*afp[0])((void*)"failure");
		}
		if(pthread_create(&tid,0,afp[2],(void*)inf)==-1)
		{
			perror("pthread_create");
			(*afp[0])((void*)"failure");
		}
	#ifdef DEBUG
		printf("%s pthread created in server\n",__FILE__);
	#endif
	}
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;

}
