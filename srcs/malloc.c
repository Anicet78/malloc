#include "malloc.h"

t_allocator malloc_singleton;
pthread_mutex_t mallock = PTHREAD_MUTEX_INITIALIZER;

void*	tinyAlloc(size_t size) {
	t_zone*			zone;
	t_tinychunk*	chunk = findTinySpace(&zone);

	if (chunk)
		return (claimTinyChunk(zone, chunk, size));

	zone = tinyZone();
	if (!zone)
		return (NULL);

	chunk = getFirstChunk(zone);

	return (claimTinyChunk(zone, chunk, size));
}

void*	smallAlloc(size_t size) {
	t_zone*			zone;
	t_smallchunk*	chunk = findSmallSpace(size, &zone);

	if (chunk)
		return (claimSmallChunk(zone, chunk, size));

	zone = smallZone();
	if (!zone)
		return (NULL);

	chunk = findSmallSpaceInZone(size, zone);
	if (!chunk)
		return (NULL);

	return (claimSmallChunk(zone, chunk, size));
}

void*	largeAlloc(size_t size) {
	t_zone* zone = largeZone(size);
	if (!zone)
		return (NULL);

	t_largechunk* chunk = getFirstChunk(zone);

	return (claimLargeChunk(zone, chunk, size));
}

void*	exitM(void *ptr) {
	// pthread_mutex_unlock(&mallock);
	return (ptr);
}

void*	malloc(size_t size) {

	// pthread_mutex_lock(&mallock);

	if (size <= MALLOC_TINY_SIZE_LIMIT)
		return (exitM(tinyAlloc(size)));
	else if (size <= MALLOC_SMALL_SIZE_LIMIT)
		return (exitM(smallAlloc(size)));
	return (exitM(largeAlloc(size)));
}
