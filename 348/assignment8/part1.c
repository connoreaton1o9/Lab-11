
#include <stdio.h>
#include <stdbool.h>




void print_combos(int score) {
	for (int a = 0; a <= score/8; a++)
		for (int b = 0; b <= score/7; b++)
			for (int c = 0; c <= score/6; c++)
				for (int d = 0; d <= score/3; d++)
					for (int e = 0; e <= score/2; e++) {
						if (8*a + 7*b + 6*c + 3*d + 2*e == score) {
							printf("TD+2:%d TD+1:%d TD:%d FG:%d Safety:%d\n", a, b, c, d, e);
		}
	}
}

int main(void) {
	int x = 0;
	
	while (x != 1) {
		printf("Enter a Football Score: ");
		scanf("%d", &x);
		if (x < 1)
			printf("Invalid Input\n");	
		if (x == 1)
			break;

		print_combos(x);
		

	}
	return 0;
}
