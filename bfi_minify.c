#include "common.h"

void bfi_minify(const char *original_source, usize original_length, u8 *tape) {

	u8 *source;
	usize length;
	{
		length = 0;

		for (usize i = 0; i < original_length; ++i) {
			switch (original_source[i]) {
			case '>':
			case '<':
			case '+':
			case '-':
			case '.':
			case ',':
			case '[':
			case ']':
				length += 1;
			}
		}

		source = malloc(length);

		for (usize i = 0, new_i = 0; i < original_length; ++i) {
			switch (original_source[i]) {
			case '>':
			case '<':
			case '+':
			case '-':
			case '.':
			case ',':
			case '[':
			case ']':
				source[new_i] = original_source[i];
				++new_i;
			}
		}
	}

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
		default:
			__builtin_unreachable();
		}
		++ip;
	}

	free(source);
}
