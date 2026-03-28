#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"


void* (*afp[NOF])(void*);
void* exitproject(void*);
void* infra_server(void*);
void* myfunction(void*);
void* shut_server(void*);
void* read_result(void*);

int init()
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	afp[0]=exitproject;
	afp[1]=infra_server;
	afp[2]=myfunction;
	afp[3]=shut_server;
	afp[4]=read_result;
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;

}
