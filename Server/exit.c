#include"../common/header.h"
#include"../common/data.h"
#include"../common/declare.h"


void*  exitproject(void *arg)
{
#ifdef DEBUG
	printf("%s Begin\n",__FILE__);
#endif
	if(strncmp((char*)arg,"success",7)==0)
	{
		printf("going to exit sucessfully\n");
		exit(EXIT_SUCCESS);
	}
	else
	{
		printf("going to exit with failure\n");
		exit(EXIT_FAILURE);
	}
		
#ifdef DEBUG
	printf("%s End\n",__FILE__);
#endif
	return 0;

}
