#include "malloc_internal.h"



static bool verifyTiny(t_tinychunk* chunk, t_zone* zone, bool shouldBeAllocated) {
	if (isAllocated(chunk) != shouldBeAllocated)
		return (NULL);
}

t_zone* checkPtr(void* ptr, bool shouldBeAllocated) {
	t_zone* currentZone = malloc_singleton.tiny;
	while (currentZone) {
		if (ptr > currentZone && ptr < currentZone + currentZone->size) {
			t_tinychunk*	chunk = getFirstChunk(currentZone);
			t_tinychunk*	zone_limit = (t_tinychunk *)((uint64_t)currentZone + currentZone->size);
			uint64_t		chunk_size = align(sizeof(t_tinychunk)) + align(MALLOC_TINY_SIZE_LIMIT);

			while ((t_tinychunk *)((uint64_t)chunk + 2*chunk_size) <= zone_limit) {
				if (getTinyChunkData(chunk) == ptr)
					return (verifyTiny(chunk, currentZone, shouldBeAllocated));
				chunk = chunk->next;
			}
			return (NULL);
		}
		currentZone = currentZone->next;
	}

	currentZone = malloc_singleton.small;
	while (currentZone) {

	}

	currentZone = malloc_singleton.small;
	while (currentZone) {

	}

	return (NULL);
}
