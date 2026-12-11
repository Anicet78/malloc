#include <stdlib.h>
#include "malloc.h"

int test3(void) {
	void* test = malloc(500);
	show_alloc_mem();
	test = realloc(test, 20);
	show_alloc_mem();
	test = realloc(test, 40);
	show_alloc_mem();
	test = realloc(test, 600);
	show_alloc_mem();
	free(test);
	show_alloc_mem_ex();
	return (0);
}
