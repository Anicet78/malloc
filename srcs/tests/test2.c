#include "malloc.h"
#include "libft.h"
#include "color.h"

int test2(void) {
	char *test = malloc(32);
	if (!test) {
		ft_printf("%sMALLOC FAILED%s\n", COLOR_LIGHT_RED, COLOR_NC);
		return 1;
	}
	char *test2 = malloc(32);
	test[0] = 'A';
	test[15] = 'B';
	test2[15] = 'C';
	char *test3 = malloc(128);
	memset(test3, 0x42, 128);
	char *test4 = malloc(16385);
	memset(test4, 0xFF, 16385);
	show_alloc_mem_ex();
	return 0;
}
