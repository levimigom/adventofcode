/**
 *	author: levimigom
 *	created: 2026-12-01 20:51:20
 **/
#include <stdio.h>
#include <stdlib.h>
#define LIM 1000

struct crate {
	short int id, frequency;
};

int cmp(const void* a, const void* b) {
	struct crate *crate_a = *(struct crate**) a;

	if(!crate_a->frequency){
		return 1;
	}

	struct crate *crate_b = *(struct crate**) b;
	
	if(!crate_b->frequency){
		return -1;
	}

	return crate_a->frequency - crate_b->frequency;
}

int main(){
	short int i, id; 
	struct crate *crates[LIM];

	for(i = 0; i < LIM; i++){
		crates[i] = malloc(sizeof(struct crate));
		crates[i]->id = i;
		crates[i]->frequency = 0;
	}

	while(scanf("%hd", &id) != EOF){
		(crates[id]->frequency)++;
	}

	qsort(crates, LIM, sizeof(struct crate*), cmp);

	printf("%d\n", ((int) crates[0]->id) * crates[1]->id * crates[2]->id);
	
	for(i = 0; i < LIM; i++){
		free(crates[i]);
	}

	return 0;
}
