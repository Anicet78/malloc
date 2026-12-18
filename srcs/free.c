#include "malloc_internal.h"

static void	deleteZone(t_zone* zone, t_zone** zone_list) {
	if (zone->previous->next)
		zone->previous->next = zone->next;
	if (zone->next)
		zone->next->previous = zone->previous;
	if (zone == *zone_list)
		*zone_list = zone->next;
	if (*zone_list && !zone->next)
		(*zone_list)->previous = zone->previous;
	munmap(zone, calcPageSize(align(sizeof(t_zone)) + zone->size));
}

static void	freeTiny(t_tinychunk* chunk) {
	t_zone* zone = chunk->zone;

	if (malloc_singleton.env & MALLOC_CHECK_DOUBLE_FREE &&
		(chunk->size > MALLOC_TINY_SIZE_LIMIT) || !isAllocated(chunk->size)) {
		return (DoubleFreeErr(getLargeChunkData(chunk)));
	}

	malloc_singleton.free++;

	if (zone->amount <= 1 && malloc_singleton.env & MALLOC_KEEP_AREAS == 0) {
		deleteZone(zone, &malloc_singleton.tiny);
		return ;
	}

	zone->reserved -= align(sizeof(t_tinychunk)) + align(MALLOC_TINY_SIZE_LIMIT);
	zone->used -= getSize(chunk->size);
	zone->amount--;

	if (malloc_singleton.env & MALLOC_PERTURB_) {
		memset(getTinyChunkData(chunk), malloc_singleton.perturb, getSize(chunk->size));
	}

	chunk->next = zone->first_free;
	zone->first_free = chunk;
}

static void	defragmentChunk(t_zone* zone, t_smallchunk* chunk) {
	if (!chunk->next) {
		return ;
	}

	t_smallchunk* next_chunk = chunk->next;

	if (isAllocated(next_chunk->size)) {
		return ;
	}

	if (isAllocated(chunk->size)) {
		if ((uint64_t)getSmallChunkData(chunk) + (uint64_t)align(getSize(chunk->size)) == (uint64_t)next_chunk)
			return ;

		t_smallchunk* new_chunk = getSmallChunkData(chunk) + align(getSize(chunk->size));

		chunk->next = new_chunk;
		if (next_chunk->next)
			next_chunk->next->previous = new_chunk;
		else
			((t_smallchunk *)getFirstChunk(zone))->previous = new_chunk;

		new_chunk->next = next_chunk->next;
		new_chunk->previous = chunk;
		new_chunk->zone = zone;
		new_chunk->size = packVariables(0, false);
	}
	else {
		chunk->next = next_chunk->next;
		if (next_chunk->next)
			next_chunk->next->previous = chunk;
	}
}

static void	freeSmall(t_smallchunk* chunk) {
	t_zone* zone = chunk->zone;

	if (malloc_singleton.env & MALLOC_CHECK_DOUBLE_FREE && !isAllocated(chunk->size)) {
		return (DoubleFreeErr(getSmallChunkData(chunk)));
	}

	malloc_singleton.free++;

	if (zone->amount <= 1 && malloc_singleton.env & MALLOC_KEEP_AREAS == 0) {
		deleteZone(zone, &malloc_singleton.small);
		return ;
	}

	zone->reserved -= (align(sizeof(t_smallchunk)) + align(getSize(chunk->size)));
	zone->used -= getSize(chunk->size);
	zone->amount--;

	if (malloc_singleton.env & MALLOC_PERTURB_) {
		memset(getTinyChunkData(chunk), malloc_singleton.perturb, getSize(chunk->size));
	}

	chunk->size = setAllocated(chunk->size, false);

	defragmentChunk(zone, chunk);
	defragmentChunk(zone, chunk->previous);

	chunk->size = packVariables(0, false);
}

static void	freeLarge(t_largechunk* chunk) {
	if (malloc_singleton.env & MALLOC_CHECK_DOUBLE_FREE && !isAllocated(chunk->size)) {
		return (DoubleFreeErr(getLargeChunkData(chunk)));
	}

	malloc_singleton.free++;
	deleteZone(chunk->zone, &malloc_singleton.large);
}

void	free(void* ptr) {
	if (ptr == NULL)
		return ;

	pthread_mutex_lock(&mallock);

	t_zone* zone;
	if (malloc_singleton.env & MALLOC_CHECK_PTR)
		zone = checkPtr(ptr, true);
	else
		zone = (t_zone *)(*(uint64_t *)(ptr - 8));

	if (zone == NULL) {
		pthread_mutex_unlock(&mallock);
		return ;
	}

	if (zone->page_size == TINY)
		freeTiny(ptr - align(sizeof(t_tinychunk)));
	else if (zone->page_size == SMALL)
		freeSmall(ptr - align(sizeof(t_smallchunk)));
	else
		freeLarge(ptr - align(sizeof(t_largechunk)));

	pthread_mutex_unlock(&mallock);
}
