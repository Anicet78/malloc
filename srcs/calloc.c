#include "malloc_internal.h"

void	*calloc(size_t nmemb, size_t size) {
	if (size != 0 && nmemb > SIZE_MAX / size)
		return NULL;

	void* ptr = malloc(nmemb * size);
	if (!ptr)
		return (NULL);

	ft_memset(ptr, 0, nmemb * size);
	return (ptr);
}
