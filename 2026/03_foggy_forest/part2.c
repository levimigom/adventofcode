/**
 *	author: levimigom
 *	created: 2026-12-08 17:11:32
 **/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MAX_ROW_LEN 512
#define TREE '#'

int abs(int n){ return(n < 0 ? -n : n); }

bool is_within_bounds(int rows, int cols, int row, int col){
	return(0 <= row && row < rows && 0 <= col && col < cols);
}

int count_squares_for_ul_corner(char **map, int rows, int cols, int ul_row, int ul_col){
	int ll_row, ll_col, row_diff, col_diff, square_count;

	square_count = 0;
	for(ll_row = ul_row + 1; ll_row < rows; ll_row++){
		for(ll_col = 0; ll_col <= ul_col; ll_col++){
			if(map[ll_row][ll_col] != TREE){
				continue;
			}

			row_diff = abs(ll_row - ul_row);
			col_diff = abs(ll_col - ul_col);

			int ur_row = ul_row + col_diff;
			int ur_col = ul_col + row_diff;
			
			int lr_row = ll_row + col_diff;
			int lr_col = ll_col + row_diff;

			if(is_within_bounds(rows, cols, ur_row, ur_col) && map[ur_row][ur_col] == TREE
				&& is_within_bounds(rows, cols, lr_row, lr_col) && map[lr_row][lr_col] == TREE){
				
				printf("Found square: %d,%d -> %d,%d and %d,%d -> %d,%d\n", ul_row, ul_col, ll_row, ll_col, ur_row, ur_col, lr_row, lr_col);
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
