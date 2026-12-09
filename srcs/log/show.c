#include "malloc_internal.h"

static void	printTiny(uint64_t* total_bytes) {
	if (!malloc_singleton.tiny)
		return ;

	sort(&malloc_singleton.tiny);

	t_zone*	current_zone = malloc_singleton.tiny;

	while (current_zone) {
		t_tinychunk*	current_chunk = getFirstChunk(current_zone);
		t_tinychunk*	zone_limit = (void *)(current_chunk) + current_zone->size;
		uint64_t		chunk_size = align(sizeof(t_tinychunk)) + align(MALLOC_TINY_SIZE_LIMIT);

		ft_printf("TINY : %p\n", current_zone);

		(*total_bytes) += current_zone->used;

		while (current_chunk < zone_limit) {
			if (isAllocated(current_chunk->size)) {
				ft_printf("%p — %p : %lu byte%s\n",
					(uint64_t)getTinyChunkData(current_chunk),
					(uint64_t)getTinyChunkData(current_chunk) + getSize(current_chunk->size),
					getSize(current_chunk->size),
					getSize(current_chunk->size) == 1 ? "" : "s"
				);
			}
			current_chunk = (t_tinychunk *)((uint64_t)current_chunk + chunk_size);
		}

		current_zone = current_zone->next;
	}
}

static void	printSmall(uint64_t* total_bytes) {
	if (!malloc_singleton.small)
		return ;

	sort(&malloc_singleton.small);

	t_zone*	current_zone = malloc_singleton.small;

	while (current_zone) {
		t_smallchunk*	current_chunk = getFirstChunk(current_zone);

		ft_printf("SMALL : %p\n", current_zone);

		(*total_bytes) += current_zone->used;

		while (current_chunk) {
			if (isAllocated(current_chunk->size)) {
				ft_printf("%p — %p : %lu byte%s\n",
					(uint64_t)getSmallChunkData(current_chunk),
					(uint64_t)getSmallChunkData(current_chunk) + getSize(current_chunk->size),
					getSize(current_chunk->size),
					getSize(current_chunk->size) == 1 ? "" : "s"
				);
			}
			current_chunk = current_chunk->next;
		}

		current_zone = current_zone->next;
	}
}

static void	printLarge(uint64_t* total_bytes) {
	if (!malloc_singleton.large)
		return ;

	sort(&malloc_singleton.large);

	t_zone*	current_zone = malloc_singleton.large->next;

	while (current_zone) {
		t_largechunk* current_chunk = getFirstChunk(current_zone);

		ft_printf("LARGE : %p\n", current_zone);

		(*total_bytes) += current_zone->used;

		ft_printf("%p — %p : %lu byte%s\n",
			(uint64_t)getLargeChunkData(current_chunk),
			(uint64_t)getLargeChunkData(current_chunk) + getSize(current_chunk->size),
			getSize(current_chunk->size),
			getSize(current_chunk->size) == 1 ? "" : "s"
		);

		current_zone = current_zone->next;
	}
}

void	show_alloc_mem() {
	ft_printf("\n%s<<<<<<<<<< MALLOC >>>>>>>>>>%s\n\n", COLOR_LIGHT_PURPLE, COLOR_NC);

	pthread_mutex_lock(&mallock);

	uint64_t total_bytes = 0;

	printTiny(&total_bytes);
	printSmall(&total_bytes);
	printLarge(&total_bytes);

	pthread_mutex_unlock(&mallock);

	ft_printf("Total : %lu byte%s\n\n", total_bytes, total_bytes <= 1 ? "" : "s");
}
