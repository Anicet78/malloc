#include "malloc_internal.h"

t_tinychunk*	findTinySpace(t_zone** zone) {
	t_zone*		current_zone = malloc_singleton.tiny;

	while (current_zone) {
		if (current_zone->first_free) {
			*zone = current_zone;
			return (current_zone->first_free);
		}

		current_zone = current_zone->next;
	}

	return (NULL);
}

t_smallchunk*	findSmallSpaceInZone(size_t size, t_zone* zone) {
	if (zone->reserved + align(sizeof(t_smallchunk)) + align(size) > zone->size)
		return (NULL);

	t_smallchunk* current_chunk = getFirstChunk(zone);

	while (current_chunk) {
		if (!isAllocated(current_chunk->size)) {
			if (current_chunk->next) {
				if ((uint64_t)current_chunk->next - (uint64_t)getSmallChunkData(current_chunk) >= size)
					return (current_chunk);
			}
			else if ((uint64_t)getZoneEnd(zone) - (uint64_t)getSmallChunkData(current_chunk) >= size){
				return (current_chunk);
			}
		}
		else if (!current_chunk->next && (uint64_t)getZoneEnd(zone) - (uint64_t)getSmallChunkData(current_chunk) >= align(getSize(current_chunk->size)) + align(sizeof(t_smallchunk)) + size) {
			t_smallchunk* new_chunk = getSmallChunkData(current_chunk) + align(getSize(current_chunk->size));

			current_chunk->next = new_chunk;
			new_chunk->next = NULL;
			new_chunk->previous = current_chunk;
			new_chunk->size = packVariables(0, false);
			new_chunk->zone = zone;
			((t_smallchunk *)getFirstChunk(zone))->previous = new_chunk;
		}

		current_chunk = current_chunk->next;
	}

	return (current_chunk);
}

t_smallchunk*	findSmallSpace(size_t size, t_zone** zone) {
	t_zone*		current_zone = malloc_singleton.small;

	while (current_zone) {
		t_smallchunk* found_chunk = findSmallSpaceInZone(size, current_zone);

		if (found_chunk) {
			*zone = current_zone;
			return (found_chunk);
		}

		current_zone = current_zone->next;
	}

	return (NULL);
}

void*	claimTinyChunk(t_zone* zone, t_tinychunk* chunk, size_t size) {
	zone->first_free = ((t_tinychunk *)zone->first_free)->next;

	chunk->size = packVariables(size, true);;
	chunk->zone = zone;

	zone->reserved += align(sizeof(t_tinychunk)) + align(MALLOC_TINY_SIZE_LIMIT);
	zone->used += size;
	zone->amount++;

	if (malloc_singleton.env & MALLOC_PERTURB_) {
		memset(getTinyChunkData(chunk), malloc_singleton.perturb, getSize(chunk->size));
	}

	return (getTinyChunkData(chunk));
}

static void	fragmentSmallChunk(t_zone* zone, t_smallchunk* chunk, uint64_t full_size) {
	if (!chunk->next)
		return ;

	t_smallchunk*	next_chunk = chunk->next;
	t_smallchunk*	new_chunk = (void *)((uint64_t)chunk + (uint64_t)full_size);

	if (isAllocated(next_chunk->size)) {
		if ((uint64_t)next_chunk - (uint64_t)new_chunk < align(sizeof(t_smallchunk)) + align(MALLOC_TINY_SIZE_LIMIT) + 1) {
			return ;
		}

		next_chunk->previous = new_chunk;
		new_chunk->next = next_chunk;
	}
	else {
		if (next_chunk->next)
			next_chunk->next->previous = new_chunk;
		else
			((t_smallchunk *)getFirstChunk(zone))->previous = new_chunk;

		new_chunk->next = next_chunk->next;
	}

	chunk->next = new_chunk;
	new_chunk->previous = chunk;
	new_chunk->size = packVariables(0, false);
	new_chunk->zone = zone;
}

void*	claimSmallChunk(t_zone* zone, t_smallchunk* chunk, size_t size) {
	chunk->size = packVariables(size, true);
	chunk->zone = zone;

	uint64_t full_chunk_size = align(sizeof(t_smallchunk)) + align(size);

	zone->reserved += full_chunk_size;
	zone->used += size;
	zone->amount++;

	fragmentSmallChunk(zone, chunk, full_chunk_size);

	if (malloc_singleton.env & MALLOC_PERTURB_) {
		memset(getTinyChunkData(chunk), malloc_singleton.perturb, getSize(chunk->size));
	}

	return (getSmallChunkData(chunk));
}

void*	claimLargeChunk(t_zone* zone, t_largechunk* chunk, size_t size) {
	chunk->size = packVariables(size, true);
	chunk->zone = zone;

	zone->reserved = zone->size;
	zone->used = size;
	zone->amount++;

	if (malloc_singleton.env & MALLOC_PERTURB_) {
		memset(getTinyChunkData(chunk), malloc_singleton.perturb, getSize(chunk->size));
	}

	return (getLargeChunkData(chunk));
}
