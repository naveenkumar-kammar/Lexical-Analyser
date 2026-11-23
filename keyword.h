#ifndef KEYWORD_H
#define KEYWORD_H

/* Include shared token definitions and constants */
#include "token.h"

/* Define the number of supported keywords */
#define MAX_KEYWORDS 44

/* Declare the keyword lookup function */
int isKeyword(const char *str);

#endif
