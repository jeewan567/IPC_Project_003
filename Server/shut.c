#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"


void* shut_server(void*)
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	(*afp[0])((void*)"success");
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;

}
