#include "malloc_internal.h"

#define W 96

static void rep(const char *s, int n) {
	while (n-- > 0)
		ft_printf("%s", s);
}

static void left(int depth)  { rep("║ ", depth); }
static void right(int depth) { rep(" ║", depth); ft_printf("\n"); }

static void box_open(int depth, const char *fmt, ...) {
	char	title[256] = "";
	va_list ap;

	if (fmt) {
		va_start(ap, fmt);
		vsnprintf(title, sizeof(title), fmt, ap);
		va_end(ap);
	}

	int inner	= W - 4 * depth - 2;
	int tlen	= title[0] ? (int)strlen(title) + 2 : 0;
	int l		= (inner - tlen) / 2;
	int r		= inner - tlen - l;

	if (l < 0) {
		title[inner - 2] = '\0';
		tlen = inner;
		l = 0;
		r = 0;
	}

	left(depth);
	ft_printf("╔");
	rep("═", l);
	if (title[0])
		ft_printf(" %s ", title);
	rep("═", r);
	ft_printf("╗");
	right(depth);
}

static void box_close(int depth) {
	left(depth);
	ft_printf("╚");
	rep("═", W - 4 * depth - 2);
	ft_printf("╝");
	right(depth);
}

void box_line(int depth, const char *fmt, ...) {
	char	buf[512];
	int		width = W - 4 * depth;
	int		len;
	va_list ap;

	va_start(ap, fmt);
	vsnprintf(buf, sizeof(buf), fmt, ap);
	va_end(ap);

	len = (int)strlen(buf);
	if (len > width) {
		buf[width] = '\0';
		len = width;
	}

	left(depth);
	ft_printf("%s", buf);
	rep(" ", width - len);
	right(depth);
}

void	box_print_memory(int depth, void *addr, size_t size)
{
	unsigned char	*p = addr;
	char			line[128];
	size_t			i = 0;
	size_t			j;
	int				n;

	while (p && i < size)
	{
		n = snprintf(line, sizeof(line), "0x%016lx: ", (unsigned long)(p + i));
		j = 0;
		while (j < 16)
		{
			if (i + j + 1 < size)
				n += snprintf(line + n, sizeof(line) - n, "%02x%02x ", p[i + j], p[i + j + 1]);
			else if (i + j < size)
				n += snprintf(line + n, sizeof(line) - n, "%02x   ", p[i + j]);
			else
				n += snprintf(line + n, sizeof(line) - n, "     ");
			j += 2;
		}
		j = 0;
		while (j < 16 && i + j < size)
		{
			line[n++] = ft_isprint(p[i + j]) ? p[i + j] : '.';
			j++;
		}
		line[n] = '\0';
		box_line(depth, "%s", line);
		i += 16;
	}
}

static void	printTiny(uint64_t* total_allocations, uint64_t* total_bytes) {
	if (!malloc_singleton.tiny)
		return ;

	sort(&malloc_singleton.tiny);

	t_zone* current_zone = malloc_singleton.tiny;

	box_open(1, "TINY");

	while (current_zone) {
		box_open(2, "ZONE");
		box_line(3, "Size: %lu", current_zone->size);
		box_line(3, "Reserved: %lu", current_zone->reserved);
		box_line(3, "Used: %lu", current_zone->used);
		box_line(3, "Allocation amount: %lu", current_zone->amount);

		t_tinychunk*	current_chunk = getFirstChunk(current_zone);
		t_tinychunk*	zone_limit = (void *)(current_chunk) + current_zone->size;
		uint64_t		chunk_size = align(sizeof(t_tinychunk) + MALLOC_TINY_SIZE_LIMIT);

		(*total_bytes) += current_zone->used;
		(*total_allocations) += current_zone->amount;

		while (current_chunk < zone_limit) {

			if (isAllocated(current_chunk->size)) {
				box_open(3, "CHUNK");
				box_line(4, "Status: ALLOCATED");
				box_line(4, "Size: %lu", getSize(current_chunk->size));
				if (malloc_singleton.env & MALLOC_SHOW_DUMP) {
					box_open(4, "DATA");
					box_print_memory(5, (void *)align((uint64_t)current_chunk + sizeof(t_tinychunk)), getSize(current_chunk->size));
					box_close(4);
				}
				box_close(3);
			}
			else if (malloc_singleton.env & MALLOC_SHOW_FREE) {
				box_open(3, "CHUNK");
				box_line(4, "Status: FREE");
				box_close(3);
			}
			current_chunk = (t_tinychunk *)((uint64_t)current_chunk + chunk_size);
		}

		box_close(2);

		current_zone = current_zone->next;
	}
	box_close(1);
}

static void	printSmall(uint64_t* total_allocations, uint64_t* total_bytes) {
	if (!malloc_singleton.small)
		return ;

	sort(&malloc_singleton.small);

	t_zone* current_zone = malloc_singleton.small;

	box_open(1, "MEDIUM");

	while (current_zone) {
		box_open(2, "ZONE");
		box_line(3, "Size: %lu", current_zone->size);
		box_line(3, "Reserved: %lu", current_zone->reserved);
		box_line(3, "Used: %lu", current_zone->used);
		box_line(3, "Allocation amount: %lu", current_zone->amount);

		t_smallchunk*	current_chunk = getFirstChunk(current_zone);

		(*total_bytes) += current_zone->used;
		(*total_allocations) += current_zone->amount;

		while (current_chunk) {

			if (isAllocated(current_chunk->size)) {
				box_open(3, "CHUNK");
				box_line(4, "Status: ALLOCATED");
				box_line(4, "Size: %lu", getSize(current_chunk->size));
				if (malloc_singleton.env & MALLOC_SHOW_DUMP) {
					box_open(4, "DATA");
					box_print_memory(5, (void *)align((uint64_t)current_chunk + sizeof(t_smallchunk)), getSize(current_chunk->size));
					box_close(4);
				}
				box_close(3);
			}
			else if (malloc_singleton.env & MALLOC_SHOW_FREE) {
				box_open(3, "CHUNK");
				box_line(4, "Status: FREE");
				box_close(3);
			}
			current_chunk = current_chunk->next;
		}

		box_close(2);

		current_zone = current_zone->next;
	}
	box_close(1);
}

static void	printLarge(uint64_t* total_allocations, uint64_t* total_bytes) {
	if (!malloc_singleton.large)
		return ;

	sort(&malloc_singleton.large);

	t_zone*		current_zone = malloc_singleton.large;

	box_open(1, "LARGE");

	while (current_zone) {
		box_open(2, "ZONE");

		t_largechunk* current_chunk = getFirstChunk(current_zone);

		(*total_bytes) += current_zone->used;
		(*total_allocations) += current_zone->amount;

		box_open(3, "CHUNK");
		box_line(4, "Status: ALLOCATED");
		box_line(4, "Size: %lu", getSize(current_chunk->size));
		if (malloc_singleton.env & MALLOC_SHOW_DUMP) {
			box_open(4, "DATA");
			box_print_memory(5, (void *)align((uint64_t)current_chunk + sizeof(t_largechunk)), getSize(current_chunk->size));
			box_close(4);
		}
		box_close(3);
		box_close(2);

		current_zone = current_zone->next;
	}
	box_close(1);
}

void	show_alloc_mem_ex() {
	pthread_mutex_lock(&mallock);

	box_open(0, "MALLOC");

	uint64_t total_allocations = 0;
	uint64_t total_bytes = 0;

	printTiny(&total_allocations, &total_bytes);
	printSmall(&total_allocations, &total_bytes);
	printLarge(&total_allocations, &total_bytes);

	box_open(1, "HEAP SUMMARY");
	box_line(2, "%lu allocation%s - %lu free%s",
		malloc_singleton.allocations, malloc_singleton.allocations <= 1 ? "" : "s",
		malloc_singleton.free, malloc_singleton.free <= 1 ? "" : "s");
	box_line(2, "%lu chunk%s still in use (%lu byte%s)",
		total_allocations, total_allocations <= 1 ? "" : "s",
		total_bytes, total_bytes <= 1 ? "" : "s");
	box_close(1);

	box_close(0);

	pthread_mutex_unlock(&mallock);
}
