#define NOF 5


#ifndef msgId
#define msgId "msg" 
#endif


#ifndef shmId
#define shmId "shm"
#endif


#ifndef semId
#define semId "sem"
#endif

/*
#ifndef semId
#define tsemId "tsem"
#endif
*/




extern int init();
extern void* (*afp[NOF])(void*);

extern void* exitproject(void*);
extern void* read_result(void*);
extern void* infra_server(void*);
extern void* shut_server(void*);


extern union semun sun[4];

extern void* myfunction(void*);
