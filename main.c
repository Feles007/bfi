#include "common.h"

#define TAPE_SIZE 300000

bfi_func bfi_naive, bfi_minify, bfi_sequential, bfi_jmp, bfi_jmp_cons;

void run(bfi_func f, const char *source) {
	static u8 tape[TAPE_SIZE];
	memset(tape, 0, TAPE_SIZE);
	f(source, strlen(source), tape);
}

int main(void) {
	setbuf(stdout, 0);
	run(bfi_jmp_cons, mandelbrot);
	return 0;
}
