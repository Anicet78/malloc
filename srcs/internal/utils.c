#include "malloc_internal.h"

void*	exitM(void *ptr) {
	pthread_mutex_unlock(&mallock);
	return (ptr);
}
