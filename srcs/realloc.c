#include "malloc_internal.h"

void	*realloc(void *ptr, size_t size) {
	if (ptr == NULL)
		return (malloc(size));

	if (size == 0)
		return (free(ptr), NULL);

	uint64_t og_size = getSize(*(uint64_t *)(ptr - ALIGNMENT));
	if (size == og_size)
		return (ptr);

	if (size < og_size)
		return (shrink(ptr, size, og_size));
	else
		return (grow(ptr, size, og_size));
}
