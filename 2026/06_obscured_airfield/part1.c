/**
 *	author: levimigom
 *	created: 2026-12-13 15:08:10
 **/
#include <stdio.h>
#define NEIGHBOURS 4
#define LIMIT 10000

void read_input(int lights[][NEIGHBOURS + 1], int *lights_count){
	int i, id, neighbour;
	char s[64];

	while(scanf("%s", s) != EOF){
		for(i = 0, id = 0; s[i] && s[i] != '-'; i++){
			id = (10 * id) + s[i] - '0';
		}

		for(++i, neighbour = 0; s[i]; i++){
			if(s[i] == ','){
				lights[id][++lights[id][0]] = neighbour;
				lights[neighbour][++lights[neighbour][0]] = id;
				neighbour = 0;
			} else {
				neighbour = (10 * neighbour) + s[i] - '0';	
			}
		}
	
		lights[id][++lights[id][0]] = neighbour;
		lights[neighbour][++lights[neighbour][0]] = id;
	}

	*lights_count = 0;
	for(i = 0; i < LIMIT; i++){
		if(lights[i][0]){
			*lights_count += 1;
		}
	}	
}

int bfs_longest_path(int lights[][NEIGHBOURS + 1], int id){
	int i, j, k, neighbour_id, distance[LIMIT] = { 0 }, queue[LIMIT] = { 0 };

	distance[id] = 0;
	queue[0] = id;
	
	for(i = 0, j = 1; queue[i]; i++){
		for(k = 1; k <= lights[queue[i]][0]; k++){
			neighbour_id = lights[queue[i]][k];
			if(distance[neighbour_id] == 0){
				distance[neighbour_id] = distance[queue[i]] + 1;
				queue[j++] = neighbour_id;
			}
		}
	}

	return distance[queue[i - 1]];
}

int solve(int lights[][NEIGHBOURS + 1], int lights_count){
	int i, bfs_value, min_bfs_value, min_bfs_id;

	min_bfs_value = min_bfs_id = -1;
	for(i = 0; i < LIMIT; i++){
		if(lights[i][0]){
			bfs_value = bfs_longest_path(lights, i);

			if(bfs_value < min_bfs_value || min_bfs_value == -1){
				min_bfs_value = bfs_value;
				min_bfs_id = i;
			}
		}
	}

	return min_bfs_id;
}

int main(){
	int lights_count, lights[LIMIT][NEIGHBOURS + 1] = { 0 };
	read_input(lights, &lights_count);
	printf("%d\n", solve(lights, lights_count));	

	return 0;
}
