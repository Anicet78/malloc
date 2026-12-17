#include "malloc_internal.h"

static bool verifyTiny(t_tinychunk* chunk, t_zone* zone, bool shouldBeAllocated) {
	if (isAllocated(chunk) != shouldBeAllocated) {
		if (shouldBeAllocated)
			return (NotAllocatedErr(getTinyChunkData(chunk)), false);
		return (DoubleFreeErr(getTinyChunkData(chunk)), false);
	}

	if (zone != chunk->zone)
		return (InternalChunkCorrupted(chunk), false);

	return (true);
}

static bool verifySmall(t_smallchunk* chunk, t_zone* zone, bool shouldBeAllocated) {
	if (isAllocated(chunk) != shouldBeAllocated) {
		if (shouldBeAllocated)
			return (NotAllocatedErr(getSmallChunkData(chunk)), false);
		return (DoubleFreeErr(getSmallChunkData(chunk)), false);
	}

	if (zone != chunk->zone)
		return (InternalChunkCorrupted(chunk), false);

	return (true);
}

static bool verifyLarge(t_largechunk* chunk, t_zone* zone, bool shouldBeAllocated) {
	if (isAllocated(chunk) != shouldBeAllocated) {
		if (shouldBeAllocated)
			return (NotAllocatedErr(getLargeChunkData(chunk)), false);
		return (DoubleFreeErr(getLargeChunkData(chunk)), false);
	}

	if (zone != chunk->zone)
		return (InternalChunkCorrupted(chunk), false);

	return (true);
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
					return (verifyTiny(chunk, currentZone, shouldBeAllocated) ? currentZone : NULL);
				chunk = chunk->next;
			}
			return (InvalidPtrErr(ptr), NULL);
		}
		currentZone = currentZone->next;
	}

	currentZone = malloc_singleton.small;
	while (currentZone) {
		if (ptr > currentZone && ptr < currentZone + currentZone->size) {
			t_smallchunk* chunk = getFirstChunk(currentZone);

			while (chunk) {
				if (getSmallChunkData(chunk) == ptr)
					return (verifySmall(chunk, currentZone, shouldBeAllocated) ? currentZone : NULL);
				chunk = chunk->next;
			}
			return (InvalidPtrErr(ptr), NULL);
		}
		currentZone = currentZone->next;
	}

	currentZone = malloc_singleton.large;
	while (currentZone) {
		if (ptr > currentZone && ptr < currentZone + currentZone->size) {
			t_largechunk* chunk = getFirstChunk(currentZone);

			if (getLargeChunkData(chunk) == ptr)
				return (verifyLarge(chunk, currentZone, shouldBeAllocated) ? currentZone : NULL);

			return (InvalidPtrErr(ptr), NULL);
		}
	}

	return (PtrNotFoundErr(ptr), NULL);
}
