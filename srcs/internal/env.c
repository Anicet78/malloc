#include "malloc_internal.h"

typedef struct {
	const char	*name;
	void		*dst;
	size_t		min, max;
	int			is_size;
} t_env_entry;

static const t_env_entry g_env_table[] = {
	{"MALLOC_PERTURB_",         &g_config.perturb,        0, 255,       0},
	{"MALLOC_SCRIBBLE",         &g_config.scribble,       0, 1,         0},
	{"MALLOC_MMAP_THRESHOLD_",  &g_config.mmap_threshold, 4096, 1<<30,  1},
	{"MALLOC_TOP_PAD_",         &g_config.top_pad,        0, 1<<24,     1},
};

__attribute__((constructor))
static void init(void) {
	config_init();
}

static void config_init(void) {
	for (size_t i = 0; i < sizeof(g_env_table)/sizeof(*g_env_table); i++) {
		const char *s = secure_getenv(g_env_table[i].name);
		if (!s || !*s) continue;
		char *end;
		unsigned long v = strtoul(s, &end, 10);
		if (*end != '\0' || v < g_env_table[i].min || v > g_env_table[i].max)
			continue;
		if (g_env_table[i].is_size)
			*(size_t *)g_env_table[i].dst = v;
		else
			*(int *)g_env_table[i].dst = (int)v;
	}
}
