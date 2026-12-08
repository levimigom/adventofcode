/**
 *	author: levimigom
 *	created: 2026-12-08 19:43:34
 **/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX_BARCODE_LENGTH 128

bool can_be_printed_with_n_instructions(char *barcode, int n){
	char *instructions = calloc(sizeof(char), n);
	bool can_be_printed = true;
	int i;

	for(i = 0; can_be_printed && barcode[i]; i++){
		if(i < n || instructions[i % n] == '?'){
			instructions[i % n] = barcode[i];
		} else if(barcode[i] != '?' && barcode[i] != instructions[i % n]){
			can_be_printed = false;
		}
	}

	free(instructions);
	return can_be_printed;
}

int min_instructions_needed_to_print(char *barcode){
	int i;

	for(i = 1; barcode[i] && !can_be_printed_with_n_instructions(barcode, i); i++);

	return i;
}

int main(){
	char barcode[MAX_BARCODE_LENGTH];
	int required_instructions = 0;

	while(scanf("%s", barcode) != EOF){
		required_instructions += min_instructions_needed_to_print(barcode);
	}
	
	printf("%d\n", required_instructions);

	return 0;
}
