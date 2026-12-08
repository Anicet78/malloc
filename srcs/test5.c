#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <bsd/stdlib.h>
#include "malloc.h"

void* routine(void * data) {
	(void)data;

	void* lastAlloc = NULL;

	for (int i = 0; i < 500; i++) {
		unsigned int action = arc4random() % 7;
		if (action == 0 || action == 1)
			lastAlloc = malloc(arc4random() % 10000);
		else if (action == 2 || action == 3) {
			free(lastAlloc);
			lastAlloc = NULL;
		}
		else if (action == 4)
			lastAlloc = realloc(lastAlloc, arc4random() % 64);
		else if (action == 5)
			lastAlloc = realloc(lastAlloc, arc4random() % 8192);
		else if (action == 6)
			lastAlloc = realloc(lastAlloc, arc4random() % 16000);
	}
	free(lastAlloc);

	return (NULL);
}

int main(void) {
	pthread_t threads[200];
	for (int i = 0; i < 200; i++) {
		if (pthread_create(&threads[i], NULL, &routine, NULL) != 0)
			return (1);
	}
	for (int i = 0; i < 200; i++)
		pthread_join(threads[i], NULL);
	return (0);
}
