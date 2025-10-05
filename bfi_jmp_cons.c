#include "common.h"

#define INST_P_INC      0b0011
#define INST_P_DEC      0b0010
#define INST_D_INC      0b0101
#define INST_D_DEC      0b0100
#define INST_LOOP_START 0b1000
#define INST_LOOP_END   0b1001
#define INST_WRITE      0b0000
#define INST_READ       0b0001

void bfi_jmp_cons(const char *original_source, usize original_length, u8 *tape) {

	u8 *source;
	usize length;
	{
		length            = 0;
		usize jump_points = 0;

		for (usize i = 0; i < original_length; ++i) {
			switch (original_source[i]) {
			case '[':
			case ']':
				length += sizeof(usize);
				++jump_points;
			case '>':
			case '<':
			case '+':
			case '-':
			case '.':
			case ',':
				length += 1;
			}
		}

		source = malloc(length);

		for (usize i = 0, new_i = 0; i < original_length; ++i) {
			switch (original_source[i]) {
			case '>':
				source[new_i] = INST_P_INC;
				++new_i;
				break;
			case '<':
				source[new_i] = INST_P_DEC;
				++new_i;
				break;
			case '+':
				source[new_i] = INST_D_INC;
				++new_i;
				break;
			case '-':
				source[new_i] = INST_D_DEC;
				++new_i;
				break;
			case '.':
				source[new_i] = INST_WRITE;
				++new_i;
				break;
			case ',':
				source[new_i] = INST_READ;
				++new_i;
				break;
			case '[':
				source[new_i] = INST_LOOP_START;
				new_i += 1 + sizeof(usize);
				break;
			case ']':
				source[new_i] = INST_LOOP_END;
				new_i += 1 + sizeof(usize);
				break;
			}
		}

		usize *jump_buffer = malloc(sizeof(usize) * jump_points);

		for (usize i = 0, jump_index = 0; i < length; ++i) {
			if (source[i] == INST_LOOP_START) {
				usize ip      = i;
				usize counter = 1;

				for (;;) {
					if (counter == 0 && source[ip] == INST_LOOP_END) break;
					++ip;
					if (source[ip] == INST_LOOP_START) ++counter;
					else if (source[ip] == INST_LOOP_END) --counter;
				}

				ip += sizeof(usize);

				memcpy(jump_buffer + jump_index, &ip, sizeof(usize));
				jump_index += 1;
			} else if (source[i] == INST_LOOP_END) {
				usize ip      = i;
				usize counter = 1;

				for (;;) {
					if (counter == 0 && source[ip] == INST_LOOP_START) break;
					--ip;
					if (source[ip] == INST_LOOP_START) --counter;
					else if (source[ip] == INST_LOOP_END) ++counter;
				}

				ip += sizeof(usize);

				memcpy(jump_buffer + jump_index, &ip, sizeof(usize));
				jump_index += 1;
			}
		}

		for (usize i = 0, jump_index = 0; i < length; ++i) {
			if (source[i] == INST_LOOP_START) {
				memcpy(source + i + 1, jump_buffer + jump_index, sizeof(usize));
				jump_index += 1;
				i += 8;
			} else if (source[i] == INST_LOOP_END) {
				memcpy(source + i + 1, jump_buffer + jump_index, sizeof(usize));
				jump_index += 1;
				i += 8;
			}
		}

		free(jump_buffer);
	}

	usize ip = 0;
	usize dp = 0;

	for (;;) {
		if (ip >= length) {
			break;
		}
		u8 op = source[ip];

		// dp
		if (op & 2) {
			dp += (op & 1) * 2 - 1;
		}
		// *dp
		else if (op & 4) {
			tape[dp] += (op & 1) * 2 - 1;
		}
		// jump
		else if (op & 8) {
			if ((op & 1) == !!tape[dp]) {
				memcpy(&ip, source + ip + 1, sizeof(usize));
			} else {
				ip += sizeof(usize);
			}
		}
		// Must be I/O
		else {
			if (op & 1) {
				tape[dp] = getchar();
			} else {
				putchar(tape[dp]);
			}
		}

		++ip;
	}

	free(source);
}
