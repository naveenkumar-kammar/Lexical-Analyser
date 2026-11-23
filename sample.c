
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 10000

char keywords[][20] =
{
    "auto", "break", "case", "char", "const", "continue",
    "default", "do", "double", "else", "enum", "extern",
    "float", "for", "goto", "if", "int", "long",
    "register", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while"
};

char operators[][4] =
{
    "+", "-", "*", "/", "%", "=",
    "++", "--", "+=", "-=", "*=", "/=",
    "%=", "==", "!=", "<", ">", "<=",
    ">=", "&&", "||", "!", "&", "|",
    "^", "~", "<<", ">>", "<<=", ">>=",
    "&=", "|=", "^=", "->"
};

char special_chars[] = "(){}[];,.:?#";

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
int total_tokens = 0;

int is_keyword(char str[])
{
    int i;

    for(i = 0; i < 32; i++)
    {
        if(strcmp(str, keywords[i]) == 0)
            return 1;
    }

    return 0;
}

int is_operator(char str[])
{
    int i;

    for(i = 0; i < 35; i++)
    {
        if(strcmp(str, operators[i]) == 0)
            return 1;
    }

    return 0;
}

void analyze(char source[])
{
    int i = 0;
    int j;
    char token[MAX];

    while(source[i] != '\0')
    {
        if(isspace((unsigned char)source[i]))
        {
            i++;
            continue;
        }

        /* Preprocessor directive */
        if(source[i] == '#' &&
           (i == 0 || source[i - 1] == '\n'))
        {
            preprocessor_count++;
            total_tokens++;

            while(source[i] != '\0' && source[i] != '\n')
                i++;

            continue;
        }

        /* Single-line comments */
        if(source[i] == '/' && source[i + 1] == '/')
        {
            while(source[i] != '\0' && source[i] != '\n')
                i++;

            continue;
        }

        /* Multi-line comments */
        if(source[i] == '/' && source[i + 1] == '*')
        {
            i += 2;

            while(source[i] != '\0' &&
                  !(source[i] == '*' && source[i + 1] == '/'))
                i++;

            if(source[i] != '\0')
                i += 2;

            continue;
        }

        /* String literal */
        if(source[i] == '"')
        {
            string_count++;
            total_tokens++;
            i++;

            while(source[i] != '\0')
            {
                if(source[i] == '\\' && source[i + 1] != '\0')
                {
                    i += 2;
                    continue;
                }

                if(source[i] == '"')
                {
                    i++;
                    break;
                }

                i++;
            }

            continue;
        }

        /* Character constant */
        if(source[i] == '\'')
        {
            character_count++;
            total_tokens++;
            i++;

            while(source[i] != '\0')
            {
                if(source[i] == '\\' && source[i + 1] != '\0')
                {
                    i += 2;
                    continue;
                }

                if(source[i] == '\'')
                {
                    i++;
                    break;
                }

                i++;
            }

            continue;
        }

        /* Identifier or keyword */
        if(isalpha((unsigned char)source[i]) || source[i] == '_')
        {
            j = 0;

            while(isalnum((unsigned char)source[i]) ||
                  source[i] == '_')
            {
                token[j++] = source[i++];
            }

            token[j] = '\0';
            total_tokens++;

            if(is_keyword(token))
                keyword_count++;
            else
                identifier_count++;

            continue;
        }

        /* Integer or floating-point constant */
        if(isdigit((unsigned char)source[i]))
        {
            j = 0;

            while(isalnum((unsigned char)source[i]) ||
                  source[i] == '.' || source[i] == '_')
            {
                token[j++] = source[i++];
            }

            token[j] = '\0';
            total_tokens++;

            if(strchr(token, '.') != NULL)
                float_count++;
            else
                integer_count++;

            continue;
        }

        /* Operator */
        {
            int found = 0;
            int length = 0;
            char temp[4];

            for(j = 3; j >= 1; j--)
            {
                strncpy(temp, source + i, j);
                temp[j] = '\0';

                if(is_operator(temp))
                {
                    length = j;
                    found = 1;
                    break;
                }
            }

            if(found)
            {
                operator_count++;
                total_tokens++;
                i += length;
                continue;
            }
        }

        /* Special characters */
        if(strchr(special_chars, source[i]) != NULL)
        {
            special_count++;
            total_tokens++;
            i++;
            continue;
        }

        /* Unknown characters */
        unknown_count++;
        total_tokens++;
        i++;
    }
}

void display_summary(void)
{
    printf("\n");
    printf("+------------------------------------------------------------+\n");
    printf("| ANALYSIS SUMMARY                                           |\n");
    printf("+-------------------------------+----------------------------+\n");

    printf("| TOTAL TOKENS PROCESSED        | %-26d |\n", total_tokens);
    printf("| KEYWORDS                      | %-26d |\n", keyword_count);
    printf("| IDENTIFIERS                   | %-26d |\n", identifier_count);
    printf("| OPERATORS                     | %-26d |\n", operator_count);
    printf("| INTEGER CONSTANTS             | %-26d |\n", integer_count);
    printf("| FLOATING-POINT CONSTANTS      | %-26d |\n", float_count);
    printf("| STRING LITERALS               | %-26d |\n", string_count);
    printf("| CHARACTER CONSTANTS           | %-26d |\n", character_count);
    printf("| SPECIAL CHARACTERS             | %-26d |\n", special_count);
    printf("| PREPROCESSOR DIRECTIVES       | %-26d |\n", preprocessor_count);
    printf("| UNKNOWN                       | %-26d |\n", unknown_count);

    printf("+-------------------------------+----------------------------+\n");
}

int main(int argc, char *argv[])
{
    FILE *fp;
    char source[MAX];
    int ch;
    int i = 0;

    if(argc != 2)
    {
        printf("Usage: ./lexer filename.c\n");
        return 1;
    }

    fp = fopen(argv[1], "r");

    if(fp == NULL)
    {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    while((ch = fgetc(fp)) != EOF && i < MAX - 1)
    {
        source[i++] = ch;
    }

    source[i] = '\0';

    fclose(fp);

    analyze(source);

    display_summary();

    return 0;
}
