#ifndef LEXER_H
#define LEXER_H

/* Include shared token definitions */
#include "token.h"

/* Declare the lexer initialization function */
int initializeLexer(const char *filename);

/* Close the source file */
void closeLexer(void);

/* Declare the next-token retrieval function */
Token getNextToken(void);

#endif
