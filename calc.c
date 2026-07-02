#include<stdio.h>

int main() {
	int a_o, b_o, a, b, res = 0;

	char op = ' ';
	scanf("%d ", &a_o); 
	scanf("%c", &op);
	
	if (op != '!')
	       	scanf(" %d", &b_o);
	
	for (int i = 0; i < 100000000; i++) {
		a = a_o;
		b = b_o;
		switch(op) {
			case '+':
				res = a + b;
				break;
			case '-':
				res = a - b;
				break;
			case '*':
				res = a * b;
				break;
			case '/':
				res = a / b;
				break;
			case '!':
				res = a;
				while (a > 2)
					res *= --a;
				break;
			default:
				printf("Error, operação não reconhecida");
				return 0;
			}
	}
	res &= 0xF;
	if (res & 0x8) 
		res |= -16;

	printf("Resultado: %d\n", res);

}
