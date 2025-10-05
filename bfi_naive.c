#include "common.h"

void bfi_naive(const char *source, usize length, u8 *tape) {
	usize ip = 0;
	usize dp = 0;

	for (;;) {
		if (ip >= length) {
			break;
		}
		switch (source[ip]) {
		case '>':
			++dp;
			break;
		case '<':
			--dp;
			break;
		case '+':
			++tape[dp];
			break;
		case '-':
			--tape[dp];
			break;
		case '.':
			putchar(tape[dp]);
			break;
		case ',':
			tape[dp] = getchar();
			break;
		case '[':
			if (tape[dp] == 0) {
				usize counter = 1;
				for (;;) {
					if (counter == 0 && source[ip] == ']') break;
					++ip;
					if (source[ip] == '[') ++counter;
					else if (source[ip] == ']') --counter;
				}
			}
			break;
		case ']':
			if (tape[dp] != 0) {
				usize counter = 1;
				for (;;) {
					if (counter == 0 && source[ip] == '[') break;
					--ip;
					if (source[ip] == '[') --counter;
					else if (source[ip] == ']') ++counter;
				}
			}
			break;
		}
		++ip;
	}
}
