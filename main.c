#include <stdio.h>
#include "lexer.h"
#include "token_utils.h"

/*  */
int main(void)
{
    /*  */
    Token token;
    int token_count = 0;

    /*  */
    printf(CYAN "\n+================================================================+\n" RESET);
    printf(BRIGHT_BLUE "|                       LEXICAL ANALYSER                         |\n" RESET);
    printf(CYAN "+================================================================+\n\n" RESET);

    /*  */
    if(initializeLexer("sample.c") == FAILURE)
    {
        printf(RED "File opening failed!\n\n" RESET);

        /*  */
        token = getNextToken();

        /*  */
        printf(ORANGE "Token type: %s\n\n" RESET, getTokenTypeName(token.type));

        return 1;
    }

    printf(MAGENTA "~~~~~~~~~~~~~~~~~~~~ LEXICAL ANALYSIS REPORT ~~~~~~~~~~~~~~~~~~~~\n\n" RESET);

    /*  */
    printf(GRAY "+-------------------------------+-------------------------------+\n" RESET);
    printf(PURPLE "| TOKEN                         | TOKEN TYPE                    |\n" RESET);
    printf(GRAY "+-------------------------------+-------------------------------+\n" RESET);

    /*  */
    while(1)
    {
        /*  */
        token = getNextToken();

        /*  */
        if(token.type == END_OF_FILE)
        {
            break;
        }

        /*  */
        printf(GREEN "| %-29s | %-29s |\n" RESET, token.lexeme, getTokenTypeName(token.type));

        token_count++;
    }

    /*  */
    closeLexer();

    printf(GRAY "+-------------------------------+-------------------------------+\n" RESET);
    printf(BLUE "| TOTAL TOKENS : %-46d |\n" RESET, token_count);
    printf(GRAY "+---------------------------------------------------------------+\n\n" RESET);

    return 0;
}
