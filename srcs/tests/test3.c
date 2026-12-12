#include <stdlib.h>
#include "malloc.h"

int test3(void) {
	void* test = malloc(500);
	show_alloc_mem_ex();
	test = realloc(test, 20);
	show_alloc_mem_ex();
	test = realloc(test, 40);
	show_alloc_mem_ex();
	test = realloc(test, 600);
	show_alloc_mem_ex();
	free(test);
	show_alloc_mem_ex();
	return (0);
}
