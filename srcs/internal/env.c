#include "malloc_internal.h"

static void config_init(void) {
	static const t_env_entry env_table[] = {
		{"MALLOC_KEEP_AREAS", MALLOC_KEEP_AREAS, 1},
		{"MALLOC_CHECK_DOUBLE_FREE", MALLOC_CHECK_DOUBLE_FREE, 1},
		{"MALLOC_CHECK_PTR", MALLOC_CHECK_PTR, 1},
		{"MALLOC_HISTORY", MALLOC_HISTORY, 1},
		{"MALLOC_SHOW_DUMP", MALLOC_SHOW_DUMP, 1},
		{"MALLOC_SHOW_FREE", MALLOC_SHOW_FREE, 1},
		{"MALLOC_ABORT_ON_ERROR", MALLOC_ABORT_ON_ERROR, 1},
		{"MALLOC_PERTURB_", MALLOC_PERTURB_, 255},
		{"MALLOC_ERROR_FD", MALLOC_ERROR_FD, 1024},
	};

	malloc_singleton.error_fd = STDERR_FILENO;

	for (size_t i = 0; i < sizeof(env_table)/sizeof(*env_table); i++) {
		const char *s = secure_getenv(env_table[i].name);
		if (!s || !*s) continue;
		char *end;
		unsigned long v = strtoul(s, &end, 10);
		if (*end != '\0' || v < 0 || v > env_table[i].max)
			continue;
		if (env_table[i].flag & MALLOC_PERTURB_)
			malloc_singleton.perturb = v;
		else if (env_table[i].flag & MALLOC_ERROR_FD)
			malloc_singleton.error_fd = v;
		malloc_singleton.env |= env_table[i].flag;
	}
}

__attribute__((constructor))
static void init(void) {
	config_init();
}
