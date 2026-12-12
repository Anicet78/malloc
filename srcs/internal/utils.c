#include "malloc_internal.h"

void*	exitM(void *ptr) {
	if (ptr)
		malloc_singleton.allocations++;
	pthread_mutex_unlock(&mallock);
	return (ptr);
}
