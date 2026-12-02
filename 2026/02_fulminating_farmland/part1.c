/**
 *	author: levimigom
 *	created: 2026-12-02 19:41:54
 **/
#include <stdio.h>
#include <stdlib.h>
#define LEN 6
char waypoint_pattern[] = "roygbv";

int main(){
	char color;
	int position, distance;

	position = distance = 0;
	while(scanf("%c", &color) != EOF && color != '\n'){
		do {
			distance++;
			position = (position + 1) % LEN;
		}
		while(waypoint_pattern[position] != color);
	}

	printf("%d\n", distance);

	return 0;
}
