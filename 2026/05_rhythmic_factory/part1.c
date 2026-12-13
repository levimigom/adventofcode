/**
 *	author: levimigom
 *	created: 2026-12-13 14:05:15
 **/
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#define LIMIT 100000

enum instruction {
	APPEND,
	MULTIPLY,
	DIVIDE,
	REPLACE,
	OCTAL,
	BACKSPACE
};

struct button {
	enum instruction i;
	int a, b;
};

bool is_digit(char c){ return('0' <= c && c <= '9'); }

struct button *parse_button(char *s){
	struct button *button = malloc(sizeof(struct button));
	int i, n;

	if(s[1] == 'o'){
		button->i = OCTAL;
	} else if(s[1] == 'b'){
		button->i = BACKSPACE;
	} else if(is_digit(s[1])){
		if(s[2] == '-'){
			button->i = REPLACE;
			button->a = s[1] - '0';
			button->b = s[4] - '0';
		} else {
			button->i = APPEND;
			button->a = s[1] - '0';
		}
	} else {
		for(i = 2, n = 0; s[i] != ']'; i++){
			n = (n * 10) + s[i] - '0';
		}

		button->a = n;
		if(s[1] == '*'){
			button->i = MULTIPLY;
		} else {
			button->i = DIVIDE;
		}
	}

	return button;
}

struct button **read_buttons(int *button_count){
	int i, capacity;
	char s[32];
	struct button **buttons;

	capacity = 2;
	buttons = calloc(sizeof(struct button*), capacity);

	for(i = 0; scanf("%s", s) != EOF; i++){
		if(i == capacity){
			capacity *= 2;
			buttons = realloc(buttons, sizeof(struct button*) * capacity);
		}

		buttons[i] = parse_button(s);
	}

	*button_count = i;
	return buttons;
}

int press_button(struct button *button, int n){
	char s[32];
	int i, result = -1;

	switch(button->i){
		case APPEND:
			result = 10 * n + button->a;
			break;
		case MULTIPLY:
			result = n * button->a;
			break;
		case DIVIDE:
			result = n / button->a;
			break;
		case REPLACE:
			sprintf(s, "%d", n);

			for(i = 0; s[i]; i++){
				if(s[i] == '0' + button->a){
					s[i] = '0' + button->b;
				}
			}

			result = atoi(s);
			break;
		case OCTAL:
			sprintf(s, "%o", n);
			result = atoi(s);
			break;
		case BACKSPACE:
			result = n / 10;
			break;
	}

	return result;
}

int solve(struct button **buttons, int button_count, int button_presses, int n, bool found[]){
	if(button_presses == 0){
		if(!found[n]){
			found[n] = true;
			return n;
		} else {
			return 0;
		}
	}

	int i, sum;

	for(i = sum = 0; i < button_count; i++){
		sum += solve(buttons, button_count, button_presses - 1, press_button(buttons[i], n), found);
	}

	return sum;
}

int main(){
	int i, button_count;
	struct button **buttons = read_buttons(&button_count);
	bool found[LIMIT] = { false };

	printf("%d\n", solve(buttons, button_count, 3, 0, found));

	for(i = 0; i < button_count; i++){
		free(buttons[i]);
	}
	free(buttons);

	return 0;
}
