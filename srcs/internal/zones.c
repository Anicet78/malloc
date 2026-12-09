#include "malloc_internal.h"

static void	initZone(t_zone* zone, uint64_t size, t_page_size page_size) {
	zone->size = size;
	zone->reserved = 0;
	zone->used = 0;
	zone->amount = 0;
	zone->page_size = page_size;
}

static void	insertZone(t_zone* zone_ptr, t_zone** zone_list) {
	if (*zone_list == NULL) {
		*zone_list = zone_ptr;
		zone_ptr->previous = zone_ptr;
		zone_ptr->next = NULL;
		return ;
	}

	zone_ptr->next = *zone_list;
	zone_ptr->previous = (*zone_list)->previous;
	(*zone_list)->previous = zone_ptr;
	*zone_list = zone_ptr;
}

t_zone*	tinyZone(void) {
	uint64_t	zone_size = calcPageSize(align(sizeof(t_zone)) + MALLOC_TINY_ZONE_SIZE);

	t_zone*	zone_ptr = newRawPage(zone_size);
	if (!zone_ptr)
		return (NULL);

	t_tinychunk*	chunk = getFirstChunk(zone_ptr);
	t_tinychunk*	zone_limit = (t_tinychunk *)((uint64_t)zone_ptr + (zone_size));
	uint64_t		chunk_size = align(sizeof(t_tinychunk)) + align(MALLOC_TINY_SIZE_LIMIT);

	zone_ptr->first_free = chunk;
	while ((t_tinychunk *)((uint64_t)chunk + 2*chunk_size) <= zone_limit) {
		chunk->next = (t_tinychunk *)((uint64_t)chunk + chunk_size);
		chunk = chunk->next;
	}
	chunk->next = NULL;

	insertZone(zone_ptr, &malloc_singleton.tiny);
	initZone(zone_ptr, zone_size - ((uint64_t)getFirstChunk(zone_ptr) - (uint64_t)zone_ptr), TINY);

	return (zone_ptr);
}

t_zone*	smallZone(void) {
	uint64_t	zone_size = calcPageSize(align(sizeof(t_zone)) + MALLOC_SMALL_ZONE_SIZE);

	t_zone*	zone_ptr = newRawPage(zone_size);
	if (!zone_ptr)
		return (NULL);

	t_smallchunk* chunk = getFirstChunk(zone_ptr);
	chunk->next = NULL;
	chunk->previous = chunk;
	chunk->size = packVariables(0, false);
	chunk->zone = zone_ptr;

	insertZone(zone_ptr, &malloc_singleton.small);
	initZone(zone_ptr, zone_size - ((uint64_t)chunk - (uint64_t)zone_ptr), SMALL);

	return (zone_ptr);
}

t_zone*	largeZone(size_t size) {
	uintptr_t zone_size = calcPageSize(align(sizeof(t_zone)) + align(sizeof(t_largechunk)) + size);

	if (zone_size < size)
		return (NULL);

	t_zone*	zone_ptr = newRawPage(zone_size);
	if (!zone_ptr)
		return (NULL);

	t_largechunk* chunk = getFirstChunk(zone_ptr);
	chunk->size = setSize(chunk->size, size);
	chunk->zone = zone_ptr;

	insertZone(zone_ptr, &malloc_singleton.large);
	initZone(zone_ptr, zone_size - ((uint64_t)chunk - (uint64_t)zone_ptr), LARGE);

	return (zone_ptr);
}
