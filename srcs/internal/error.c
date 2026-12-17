#include "malloc_internal.h"

void DoubleFreeErr(void *ptr) {
	ft_fprintf(malloc_singleton.error_fd, "Warning: double free: `%p`\n", ptr);
	if (malloc_singleton.env & MALLOC_ABORT_ON_ERROR)
		abort();
}

void NotAllocatedErr(void *ptr) {
	ft_fprintf(malloc_singleton.error_fd, "Warning: pointer not allocated: `%p`\n", ptr);
	if (malloc_singleton.env & MALLOC_ABORT_ON_ERROR)
		abort();
}

void InvalidPtrErr(void *ptr) {
	ft_fprintf(malloc_singleton.error_fd, "Warning: invalid pointer: `%p`\n", ptr);
	if (malloc_singleton.env & MALLOC_ABORT_ON_ERROR)
		abort();
}

void PtrNotFoundErr(void *ptr) {
	ft_fprintf(malloc_singleton.error_fd, "Warning: pointer not found: `%p`\n", ptr);
	if (malloc_singleton.env & MALLOC_ABORT_ON_ERROR)
		abort();
}

void InternalChunkCorrupted(void *ptr) {
	ft_fprintf(malloc_singleton.error_fd, "Warning: internal chunk corrupted: `%p`\n", ptr);
	if (malloc_singleton.env & MALLOC_ABORT_ON_ERROR)
		abort();
}
