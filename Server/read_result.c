#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"


void* read_result(void* arg)
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	Result *res;
	infra *inf;
	inf=(infra*)arg;
	sleep(10);
	res=(Result*)inf->mret;
	res->mttype=1;


#ifdef DEBUG
        printf("%s result in read_request:%f\n",__FILE__,res->result);

#endif
//	res->mttype=1;

	if(msgsnd(inf->MSGQ,res,sizeof(float),0)==-1)
	{
		perror("msgsnd");
		exit(EXIT_FAILURE);
	}
#ifdef DEBUG
        printf("%s msg send data successfully using msgsnd\n",__FILE__);
#endif
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;
}
