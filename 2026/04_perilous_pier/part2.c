/**
 *	author: levimigom
 *	created: 2026-12-08 19:43:34
 **/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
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
	char barcode[MAX_BARCODE_LENGTH], *combined_barcode;
	int size, capacity;

	size = 1;
	capacity = 128;
	combined_barcode = calloc(sizeof(char), capacity);
	combined_barcode[0] = '\0';

	while(scanf("%s", barcode) != EOF){
		size += strlen(barcode);
		
		if(capacity < size){
			capacity *= 2;
			combined_barcode = realloc(combined_barcode, sizeof(char) * capacity);
		}

		strcat(combined_barcode, barcode);
	}

	printf("%d\n", min_instructions_needed_to_print(combined_barcode));
	free(combined_barcode);

	return 0;
}
