#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <bsd/stdlib.h>
#include "malloc.h"

void* routine(void * data) {
	(void)data;

	void* lastAlloc = NULL;

	for (int i = 0; i < 300; i++) {
		unsigned int action = arc4random() % 8;
		if (action == 0)
			lastAlloc = malloc(arc4random() % 64);
		else if (action == 1)
			lastAlloc = malloc(arc4random() % 16200 + 64);
		else if (action == 2)
			lastAlloc = malloc(arc4random() % 10000 + 16384);
		else if (action == 3 || action == 4) {
			free(lastAlloc);
			lastAlloc = NULL;
		}
		else if (action == 5)
			lastAlloc = realloc(lastAlloc, arc4random() % 64);
		else if (action == 6)
			lastAlloc = realloc(lastAlloc, arc4random() % 16384 + 64);
		else if (action == 7)
			lastAlloc = realloc(lastAlloc, arc4random() % 10000 + 16384);
	}
	// free(lastAlloc);

	return (NULL);
}

int test5(void) {
	pthread_t threads[100];
	for (int i = 0; i < 100; i++) {
		if (pthread_create(&threads[i], NULL, &routine, NULL) != 0)
			return (1);
	}
	for (int i = 0; i < 100; i++)
		pthread_join(threads[i], NULL);
	show_alloc_mem_ex();
	return (0);
}
