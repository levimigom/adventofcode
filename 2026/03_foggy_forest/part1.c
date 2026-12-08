/**
 *	author: levimigom
 *	created: 2026-12-08 16:43:00
 **/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ROW_LEN 512
#define TREE '#'

int count_squares_for_ul_corner(char **map, int rows, int cols, int ul_row, int ul_col){
	int i, square_length, square_count;

	square_count = 0;
	for(i = ul_col + 1; i < cols; i++){
		if(map[ul_row][i] == TREE){
			square_length = i - ul_col;
			if(ul_row + square_length < rows && map[ul_row + square_length][ul_col] == TREE && map[ul_row + square_length][i] == TREE){
				square_count++;
			}
		}
	}

	return square_count;
}

int count_total_squares(char **map, int rows, int cols){
	int i, j, square_count;

	square_count = 0;
	for(i = 0; i < rows - 1; i++){
		for(j = 0; j < cols - 1; j++){
			if(map[i][j] != TREE){
				continue;
			}

			square_count += count_squares_for_ul_corner(map, rows, cols, i, j);
		}
	}

	return square_count;
}

char **read_map(int *rows, int *cols){
	char **map, s[MAX_ROW_LEN];
	int i, j, rows_capacity;

	rows_capacity = 2;
	map = calloc(sizeof(char*), rows_capacity);

	for(i = 0; scanf("%s", s) != EOF; i++){
		if(i == rows_capacity){
			rows_capacity *= 2;
			map = realloc(map, sizeof(char*) * rows_capacity); 
		}
		
		if(i == 0){
			*cols = strlen(s);
		}

		map[i] = calloc(sizeof(char), *cols + 1);
		strcpy(map[i], s);
	}

	*rows = i;
	return map;
}

int main(){
	int i, rows, cols;
	char **map = read_map(&rows, &cols);

	printf("%d\n", count_total_squares(map, rows, cols));

	for(i = 0; i < rows; i++){
		free(map[i]);
	}
	free(map);

	return 0;
}
