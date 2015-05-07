
#ifndef __MATRIX_H_
#define __MATRIX_H_
		 
#include "parsing_context.h"

#define __ROW_LEN  2/**< Length of a row of the precedence matrix measured in bytes. */
#define __PRECEDENCE(matrix, i, j) ((uint32_t)((((matrix)[gr_term_key(i)* __ROW_LEN + (gr_term_key(j) >> 2)]) >> (6 - 2*(gr_term_key(j) & 0x03))) & 0x03))

static const uint8_t precedence_matrix[__ROW_LEN*__TERM_LEN] = {105, 144, 89, 144, 168, 144, 93, 208, 93, 208, 170, 128};
#endif
