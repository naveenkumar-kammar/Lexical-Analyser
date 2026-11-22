#ifndef LEXER_H
#define LEXER_H

/*  */
#include "token.h"

/*  */
int initializeLexer(const char* filename);

/* Close the source file */
void closeLexer(void);

/*  */
Token getNextToken(void);

#endif
