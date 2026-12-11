#include <stdlib.h>
#include <stdio.h>

int test1(void);
int test2(void);
int test3(void);
int test4(void);
int test5(void);

int main(int ac, char **av) {
	int test = ac > 1 ? atoi(av[1]) : 0;
	switch (test) {
		case 1:
			return test1();
		case 2:
			return test2();
		case 3:
			return test3();
		case 4:
			return test4();
		case 5:
			return test5();
		default:
			return (printf("This test doesn't exist\n"), 1);
	}
}
