#include "common.h"

#define INST_P_INC      0
#define INST_P_DEC      1
#define INST_D_INC      2
#define INST_D_DEC      3
#define INST_WRITE      4
#define INST_READ       5
#define INST_LOOP_START 6
#define INST_LOOP_END   7

void bfi_sequential(const char *original_source, usize original_length, u8 *tape) {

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
				source[new_i] = INST_P_INC;
				goto found;
			case '<':
				source[new_i] = INST_P_DEC;
				goto found;
			case '+':
				source[new_i] = INST_D_INC;
				goto found;
			case '-':
				source[new_i] = INST_D_DEC;
				goto found;
			case '.':
				source[new_i] = INST_WRITE;
				goto found;
			case ',':
				source[new_i] = INST_READ;
				goto found;
			case '[':
				source[new_i] = INST_LOOP_START;
				goto found;
			case ']':
				source[new_i] = INST_LOOP_END;
				goto found;
			}
			continue;
		found:
			++new_i;
		}
	}

	usize ip = 0;
	usize dp = 0;

	for (;;) {
		if (ip >= length) {
			break;
		}
		switch (source[ip]) {
		case INST_P_INC:
			++dp;
			break;
		case INST_P_DEC:
			--dp;
			break;
		case INST_D_INC:
			++tape[dp];
			break;
		case INST_D_DEC:
			--tape[dp];
			break;
		case INST_WRITE:
			putchar(tape[dp]);
			break;
		case INST_READ:
			tape[dp] = getchar();
			break;
		case INST_LOOP_START:
			if (tape[dp] == 0) {
				usize counter = 1;
				for (;;) {
					if (counter == 0 && source[ip] == INST_LOOP_END) break;
					++ip;
					if (source[ip] == INST_LOOP_START) ++counter;
					else if (source[ip] == INST_LOOP_END) --counter;
				}
			}
			break;
		case INST_LOOP_END:
			if (tape[dp] != 0) {
				usize counter = 1;
				for (;;) {
					if (counter == 0 && source[ip] == INST_LOOP_START) break;
					--ip;
					if (source[ip] == INST_LOOP_START) --counter;
					else if (source[ip] == INST_LOOP_END) ++counter;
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
