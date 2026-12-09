#ifndef FT_MALLOC_H
# define FT_MALLOC_H

# include <aio.h>

// Malloc
void	*malloc(size_t size);
void	*calloc(size_t nmemb, size_t size);
void	*realloc(void *ptr, size_t size);
void	free(void* ptr);
void	show_alloc_mem();
void	show_alloc_mem_ex();

#endif // !FT_MALLOC_H
