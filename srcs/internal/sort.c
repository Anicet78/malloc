#include "malloc_internal.h"

static t_zone*	findCut(t_zone* lst) {
	while (lst && lst->next) {
		if (lst > lst->next) {
			t_zone* next = lst->next;
			lst->next = NULL;
			return (next);
		}
		lst = lst->next;
	}
	return (NULL);
}

static void	push(t_zone** dest, t_zone** src) {
	t_zone* node = *src;
	*src = (*src)->next;
	node->next = *dest;
	*dest = node;
}

void	sort(t_zone** zone_list) {
	t_zone* runA = *zone_list;
	t_zone* runB = findCut(runA);

	while (runB) {

		t_zone* rest = findCut(runB);
		t_zone* prevRunB = NULL;
		t_zone* topRunB = runB;

		while (runA && runB){
			if (runA < runB) {
				push(&runB, &runA);
				if (prevRunB)
					prevRunB->next = runB;
				else
					topRunB = runB;
			}
			else {
				prevRunB = runB;
				runB = runB->next;
			}
		}
		if (runA) {
			prevRunB->next = runA;
		}
		runA = topRunB;
		runB = rest;
	}

	*zone_list = runA;

	t_zone* prev = NULL;
	while (runA) {
		runA->previous = prev;
		prev = runA;
		if (!runA->next)
			(*zone_list)->previous = runA;
		runA = runA->next;
	}
}
