/**
 *	author: levimigom
 *	created: 2026-12-02 19:41:54
 **/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LEN 6
#define MAX_COLORS 1000
char optimal_order[] = "rvbgyo";

int index_of(char c, char *s){
	int index = 0;

	while(*s && *s != c){
		s++; index++;
	}

	return index;
}

int cmp(const void *a, const void *b){
     	char ca = * ((char*) a);
     	char cb = * ((char*) b);

	return index_of(ca, optimal_order) - index_of(cb, optimal_order);
}

int main(){
	char colors[MAX_COLORS];
	int i, distance;

	scanf("%s", colors);

	qsort(colors, strlen(colors), sizeof(char), cmp);

	distance = colors[0] == 'r' ? LEN : index_of(colors[0], optimal_order);
	for(i = 1; colors[i]; i++){
		distance += LEN + index_of(colors[i - 1], optimal_order) - index_of(colors[i], optimal_order);
	}

	printf("%d\n", distance);

	return 0;
}
