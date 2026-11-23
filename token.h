#ifndef TOKEN_H
#define TOKEN_H

/* Include standard input and output definitions */
#include <stdio.h>
#include <ctype.h>
#include <string.h>

/* Define token buffer size and status values */
#define MAX_TOKEN_SIZE 100
#define SUCCESS 1
#define FAILURE 0

/* Define terminal text colors */
#define RESET "\033[0m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define BRIGHT_GREEN "\033[1;32m"
#define MAGENTA "\033[1;35m"
#define GRAY "\033[0;90m"
#define BLUE "\033[0;34m"
#define PURPLE "\033[0;35m"
#define CYAN "\033[0;36m"
#define ORANGE "\033[38;5;202m"
#define BRIGHT_BLUE "\033[1;94m"

/* Define the available token categories */
typedef enum
{
    KEYWORD,
    OPERATOR,
    SPECIAL_CHARACTER,
    INTEGER_CONSTANT,
    FLOATING_CONSTANT,
    CHARACTER_CONSTANT,
    STRING_LITERAL,
    IDENTIFIER,
    UNKNOWN,
    PREPROCESSOR,
    END_OF_FILE
} TokenType;

/* Define the token data structure */
typedef struct
{
    /* Store the token text */
    char lexeme[MAX_TOKEN_SIZE];

    /* Store the token category */
    TokenType type;
} Token;

#endif
