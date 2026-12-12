#include "malloc_internal.h"

static void*	shrinkTiny(t_tinychunk* chunk, size_t size, size_t old_size) {
	chunk->size = setSize(chunk->size, size);
	chunk->zone->used -= old_size - size;
	malloc_singleton.free++;
	return (getTinyChunkData(chunk));
}

static void*	shrinkSmall(t_smallchunk* chunk, size_t size, size_t old_size) {
	chunk->size = setSize(chunk->size, size);
	chunk->zone->reserved = chunk->zone->reserved - align(old_size) + align(size);
	chunk->zone->used -= old_size - size;
	malloc_singleton.free++;
	return (getSmallChunkData(chunk));
}

static void*	shrinkLarge(t_largechunk* chunk, size_t size) {
	chunk->size = setSize(chunk->size, size);
	chunk->zone->used = size;
	malloc_singleton.free++;
	return (getLargeChunkData(chunk));
}

void*	shrink(void *ptr, size_t size, size_t old_size) {
	pthread_mutex_lock(&mallock);

	t_zone* zone = (t_zone *)(*(uint64_t *)(ptr - 8));

	if (zone->page_size == TINY)
		return (exitM(shrinkTiny(ptr - align(sizeof(t_tinychunk)), size, old_size)));
	else if (zone->page_size == SMALL)
		return (exitM(shrinkSmall(ptr - align(sizeof(t_smallchunk)), size, old_size)));
	return (exitM(shrinkLarge(ptr - align(sizeof(t_largechunk)), size)));
}
