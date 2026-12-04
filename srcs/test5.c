#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <bsd/stdlib.h>
#include "malloc.h"

void* routine(void * data) {
	(void)data;

	void* lastAlloc = NULL;

	for (int i = 0; i < 2000; i++) {
		unsigned int action = arc4random() % 2;
		if (action == 0)
			lastAlloc = malloc(arc4random() % 100000);
		else if (action == 1)
			free(lastAlloc);
	}

	return (NULL);
}

int main(void) {
	pthread_t thread;
	for (int i = 0; i < 1000; i++) {
		pthread_create(&thread, NULL, &routine, NULL);
	}
}
