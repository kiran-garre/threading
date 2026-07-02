#include <setjmp.h>

#define MAX_THREADS		16

struct thread_manager {
	jmp_buf contexts[MAX_THREADS];
	unsigned int head;
	unsigned int tail;
	unsigned int num_threads;
};

struct lock {
	_Atomic int var;
};

#define yield(TM) 							\
	if (!setjmp(TM->contexts[TM->tail])) {	\
		TM->tail++;							\
		TM->tail %= MAX_THREADS;			\
		TM->num_threads++;					\
		resume_thread(TM)					\
	}		
		

#define resume_thread(TM)						\
	if (TM->num_threads) {						\
		int old = TM->head;						\
		TM->head++;								\
		TM->head %= MAX_THREADS;				\
		TM->num_threads--;						\
		longjmp(TM->contexts[old], 1);			\
	}											
	