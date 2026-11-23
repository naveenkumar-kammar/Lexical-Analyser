#include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "token_utils.h"

/* Program entry point */
int main(int argc, char *argv[])
{
    /* Declare token storage and category counters */
    Token token;
    int token_count = 0;
    int keyword_count = 0;
    int identifier_count = 0;
    int operator_count = 0;
    int integer_count = 0;
    int float_count = 0;
    int string_count = 0;
    int character_count = 0;
    int special_count = 0;
    int preprocessor_count = 0;
    int unknown_count = 0;

    /* Display the application heading */
    printf(CYAN "\n+================================================================+\n" RESET);
    printf(BRIGHT_BLUE "|                       LEXICAL ANALYSER                         |\n" RESET);
    printf(CYAN "+================================================================+\n\n" RESET);

    /* Validate the command-line arguments */
    if (argc != 2)
    {
        printf(RED "ERROR: Invalid command-line argument\n\n" RESET);
        printf(ORANGE "Usage: %s <filename.c>\n\n" RESET, argv[0]);
        return 1;
    }

    /* Initialize the lexer with the input file */
    if (initializeLexer(argv[1]) == FAILURE)
    {
        printf(RED "File opening failed!\n\n" RESET);

        return 1;
    }

    printf(MAGENTA "~~~~~~~~~~~~~~~~~~~~ LEXICAL ANALYSIS REPORT ~~~~~~~~~~~~~~~~~~~~\n\n" RESET);

    printf(GRAY "+-------------------------------+-------------------------------+\n" RESET);
    printf(PURPLE "| TOKEN                         | TOKEN TYPE                    |\n" RESET);
    printf(GRAY "+-------------------------------+-------------------------------+\n" RESET);

    /* Process tokens until the end of the input file */
    while (1)
    {
        /* Retrieve the next token from the lexer */
        token = getNextToken();

        /* Stop processing when the end of file is reached */
        if (token.type == END_OF_FILE)
        {
            break;
        }

        /* Display the token and its category */
        printf(GREEN "| %-29s | %-29s |\n" RESET, token.lexeme, getTokenTypeName(token.type));

        /* Count token categories */
        switch (token.type)
        {
        /* Count the recognized keyword */
        case KEYWORD:
            keyword_count++;
            break;

        /* Count the recognized identifier */
        case IDENTIFIER:
            identifier_count++;
            break;

        /* Count the recognized operator */
        case OPERATOR:
            operator_count++;
            break;

        /* Count the recognized integer constant */
        case INTEGER_CONSTANT:
            integer_count++;
            break;

        /* Count the recognized floating constant */
        case FLOATING_CONSTANT:
            float_count++;
            break;

        /* Count the recognized string literal */
        case STRING_LITERAL:
            string_count++;
            break;

        /* Count the recognized character constant */
        case CHARACTER_CONSTANT:
            character_count++;
            break;

        /* Count the recognized special character */
        case SPECIAL_CHARACTER:
            special_count++;
            break;

        /* Count the recognized preprocessor directive */
        case PREPROCESSOR:
            preprocessor_count++;
            break;

        /* Count the unrecognized token */
        case UNKNOWN:
            unknown_count++;
            break;

        /* Handle any remaining token category */
        default:
            break;
        }

        /* Update the total token count */
        token_count++;
    }

    /* Close the input source file */
    closeLexer();

    printf(GRAY "+-------------------------------+-------------------------------+\n" RESET);
    printf(BLUE "| TOTAL TOKENS : %-46d |\n" RESET, token_count);
    printf(GRAY "+---------------------------------------------------------------+\n\n" RESET);

    /* Print analysis summary */
    printf(GRAY "+------------------------------------------------------------+\n" RESET);
    printf(PURPLE "| ANALYSIS SUMMARY                                           |\n" RESET);
    printf(GRAY "+-------------------------------+----------------------------+\n" RESET);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "TOTAL TOKENS PROCESSED", token_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "KEYWORDS", keyword_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "IDENTIFIERS", identifier_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "OPERATORS", operator_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "INTEGER CONSTANTS", integer_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "FLOATING-POINT CONSTANTS", float_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "STRING LITERALS", string_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "CHARACTER CONSTANTS", character_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "SPECIAL CHARACTERS", special_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "PREPROCESSOR DIRECTIVES", preprocessor_count);
    printf(BRIGHT_GREEN "| %-29s | %-26d |\n" RESET, "UNKNOWN", unknown_count);
    printf(GRAY "+------------------------------------------------------------+\n\n" RESET);

    return 0;
}
