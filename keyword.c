#include "keyword.h"

/* Document the next step in the current operation */
const char *keywords[] = {"const", "volatile", "extern", "auto", "register", "static", "signed", "unsigned", "short", "long", "double", "char",
                          "int", "float", "struct", "union", "enum", "void", "typedef", "goto", "return", "continue", "break", "if", "else",
                          "for", "while", "do", "switch", "case", "default", "sizeof", "inline", "restrict", "_Bool", "_Complex", "_Imaginary",
                          "_Alignas", "_Alignof", "_Atomic", "_Generic", "_Noreturn", "_Static_assert", "_Thread_local"};

/* Check whether a string matches a supported keyword */
int isKeyword(const char *str)
{
    /* Declare the required local variable */
    int i, size;

    /* Check the required condition */
    if (str == NULL)
    {
        return FAILURE;
    }

    /* Determine the number of entries in the list */
    size = sizeof(keywords) / sizeof(keywords[0]);

    /* Iterate through the required elements */
    for (i = 0; i < size; i++)
    {
        if (strcmp(str, keywords[i]) == 0)
        {
            return SUCCESS;
        }
    }
    return FAILURE;
}