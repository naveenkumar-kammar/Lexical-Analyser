#include "keyword.h"

/*  */
const char *keywords[] = {"const", "volatile", "extern", "auto", "register", "static", "signed", "unsigned", "short", "long", "double", "char", 
                        "int", "float", "struct", "union", "enum", "void", "typedef", "goto", "return", "continue", "break", "if", "else", 
                        "for", "while", "do", "switch", "case", "default", "sizeof"};

/*  */
int isKeyword(const char* str)
{
    /*  */
    int i, size;

    /*  */
    if(str == NULL)
    {
        return FAILURE;
    }

    /*  */
    size = sizeof(keywords) / sizeof(keywords[0]);

    /*  */
    for(i=0; i<size; i++)
    {
        if(strcmp(str, keywords[i]) == 0)
        {
            return SUCCESS;
        }
    }
    return FAILURE;
}