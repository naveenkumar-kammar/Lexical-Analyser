#include "lexer.h"
#include "token_utils.h"
#include "keyword.h"

/* Global file pointer */
static FILE *fptr = NULL;

/* Initialize the lexer */
int initializeLexer(const char *filename)
{
    /* Check for NULL filename */
    if (filename == NULL)
    {
        return FAILURE;
    }

    /* Close previously opened file */
    if (fptr != NULL)
    {
        fclose(fptr);
        fptr = NULL;
    }

    /* Open the new file in read mode */
    fptr = fopen(filename, "r");

    /* Check whether f ile opened successfully */
    if (fptr == NULL)
    {
        return FAILURE;
    }

    return SUCCESS;
}

/*  */
Token getNextToken(void)
{
    /*  */
    int ch, i = 0;
    Token token;
    int is_number = 0;
    int overflow = 0;

    /*  */
    if (fptr == NULL)
    {
        /*  */
        token.type = END_OF_FILE;
        return token;
    }

    /* Start scanning for the next token */
    next_token:

    /* Reset token variables */
    i = 0;
    is_number = 0;
    overflow = 0;

    /*  */
    token.lexeme[0] = '\0';
    token.type = UNKNOWN;

    /* Read next character */
    ch = fgetc(fptr);

    /*  */
    while(ch != EOF && isspace((unsigned char)ch))
    {
        ch = fgetc(fptr);
    }

    /*  */
    if (ch == EOF)
    {
        /*  */
        token.type = END_OF_FILE;
        return token;
    }

    /*  */
    if(isdigit((unsigned char)ch))
    {
        /*  */
        is_number = 1;
    }

    /*  */
    else if(ch == '.')
    {
        /*  */
        int next = fgetc(fptr);

        /*  */
        if(next != EOF && isdigit((unsigned char)next))
        {
            /*  */
            is_number = 1;

            /*  */
            ungetc(next, fptr);
        }

        /*  */
        else if(next != EOF)
        {
            /*  */
            ungetc(next, fptr);
        }
    }

    /*  */
    if(isalpha((unsigned char)ch) || ch == '_')
    {
        /*  */
        while (ch != EOF && (isalnum((unsigned char)ch) || ch == '_'))
        {
            /*  */
            if (i < MAX_TOKEN_SIZE - 1)
            {
                /*  */
                token.lexeme[i++] = ch;
            }
            else
            {
                /*  */
                overflow = 1;
            }

            /*  */
            ch = fgetc(fptr);
        }

        /*  */
        if(ch != EOF)
        {
            /*  */
            ungetc(ch, fptr);
        }

        /*  */
        token.lexeme[i] = '\0';
    }

    /*  */
    else if (is_number)
    {
        /* Scan numeric characters and any extra decimal points */
        while (ch != EOF && (isdigit((unsigned char)ch) || ch == '.'))
        {
            /*  */
            if (i < MAX_TOKEN_SIZE - 1)
            {
                /*  */
                token.lexeme[i++] = ch;
            }
            else
            {
                /*  */
                overflow = 1;
            }

            /*  */
            ch = fgetc(fptr);
        }

        /* Continue consuming trailing alphanumeric/dot/underscore characters until delimiter */
        if (ch != EOF && (isalpha((unsigned char)ch) || ch == '_'))
        {
            /*  */
            while (ch != EOF && (isalnum((unsigned char)ch) || ch == '_' || ch == '.'))
            {
                /*  */
                if (i < MAX_TOKEN_SIZE - 1)
                {
                    /*  */
                    token.lexeme[i++] = ch;
                }
                else
                {
                    /*  */
                    overflow = 1;
                }

                /*  */
                ch = fgetc(fptr);
            }
        }

        /* Push back the delimiter character */
        if (ch != EOF)
        {
            /*  */
            ungetc(ch, fptr);
        }

        /* Terminate lexeme */
        token.lexeme[i] = '\0';
    }

    /*  */
    else if(ch == '\'')
    {
        /*  */
        int next;
        int escaped = 0;

        /* Store opening quote */
        token.lexeme[i++] = ch;

        /* Read characters until closing quote, newline or EOF */
        while((next = fgetc(fptr)) != EOF && next != '\n')
        {
            /* Store character */
            if(i < MAX_TOKEN_SIZE - 1)
            {
                /*  */
                token.lexeme[i++] = next;
            }
            else
            {
                /*  */
                overflow = 1;
            }

            /* Handle escape sequence */
            if(escaped)
            {
                /*  */
                escaped = 0;
            }

            /*  */
            else if(next == '\\')
            {
                /*  */
                escaped = 1;
            }

            /*  */
            else if(next == '\'')
            {
                break;
            }
        }

        /* Push back newline */
        if(next == '\n')
        {
            /*  */
            ungetc(next, fptr);
        }

        /* Terminate lexeme */
        token.lexeme[i] = '\0';
    }

    /*  */
    else if(ch == '"')
    {
        /*  */
        int next;
        int escaped = 0;

        /* Store opening double quote */
        token.lexeme[i++] = ch;

        /* Read characters until closing quote, newline or EOF */
        while((next = fgetc(fptr)) != EOF && next != '\n')
        {
            /*  */
            if (i < MAX_TOKEN_SIZE - 1)
            {
                /*  */
                token.lexeme[i++] = next;
            }
            else
            {
                /*  */
                overflow = 1;
            }

            /* Handle escape sequence */
            if(escaped)
            {
                /*  */
                escaped = 0;
            }

            /*  */
            else if(next == '\\')
            {
                /*  */
                escaped = 1;
            }

            /*  */
            else if(next == '"')
            {
                break;
            }
        }

        /* Push back newline */
        if(next == '\n')
        {
            /*  */
            ungetc(next, fptr);
        }

        /* Terminate lexeme */
        token.lexeme[i] = '\0';
    }

    /*  */
    else if (ch == '#')
    {
        /*  */
        int next;

        /* Store '#' in token.lexeme */
        token.lexeme[i++] = ch;

        /* Read next character */
        next = fgetc(fptr);

        /* Skip any whitespace between '#' and the directive keyword */
        while (next == ' ' || next == '\t')
        {
            /*  */
            next = fgetc(fptr);
        }

        /* Store alphabetic characters following '#' */
        while (next != EOF && isalpha((unsigned char)next))
        {
            /*  */
            if (i < MAX_TOKEN_SIZE - 1)
            {
                /*  */
                token.lexeme[i++] = next;
            }
            else
            {
                /*  */
                overflow = 1;
            }

            /*  */
            next = fgetc(fptr);
        }

        /* Push back next character if it is not EOF */
        if (next != EOF)
        {
            /*  */
            ungetc(next, fptr);
        }

        /* Terminate token.lexeme */
        token.lexeme[i] = '\0';
    }

    /*  */
    else if (ch == '/')
    {
        /*  */
        int next;

        /*  */
        next = fgetc(fptr);

        /*  */
        if (next == '/')
        {
            /* Consume all characters until newline or EOF */
            while (next != '\n' && next != EOF)
            {
                /*  */
                next = fgetc(fptr);
            }

            /* Continue scanning for the next token */
            goto next_token;
        }

        /*  */
        else if (next == '*')
        {
            /* Track previous and current characters to detect closing delimiter */
            int prev = fgetc(fptr);
            int curr;

            /* Handle immediate EOF right after */
            if (prev == EOF)
            {
                /* Handle unterminated comment (e.g., print error or set UNKNOWN token) */
                token.type = UNKNOWN;
                strcpy(token.lexeme, "/*");
                return token;
            }

            /*  */
            curr = fgetc(fptr);

            /*  */
            while (curr != EOF)
            {
                /*  */
                if (prev == '*' && curr == '/')
                {
                    /* Comment has ended */
                    break;
                }

                /*  */
                prev = curr;

                /*  */
                curr = fgetc(fptr);
            }

            /* IF EOF occurs before */
            if (curr == EOF)
            {
                /* Handle unterminated comment */
                token.type = UNKNOWN;
                strcpy(token.lexeme, "/*");
                return token;
            }

            /* Continue scanning without recursion */
            goto next_token;
        }

        /*  */
        else if (next == '=')
        {
            token.lexeme[i++] = ch;
            token.lexeme[i++] = next;
            token.lexeme[i] = '\0';
        }
        else
        {
            /* Push back the lookahead character if it isn't EOF */
            if (next != EOF)
            {
                /*  */
                ungetc(next, fptr);
            }

            /* Store '/' as an operator */
            token.lexeme[i++] = ch;
            token.lexeme[i] = '\0';
        }
    }

    /*  */
    else if(isOperator((char[]){ch, '\0'}))
    {
        /*  */
        char temp[4];
        int next;

        /* Store first character */
        temp[0] = ch;
        temp[1] = '\0';

        /* Read second character */
        next = fgetc(fptr);

        if(next != EOF)
        {
            /*  */
            temp[1] = next;
            temp[2] = '\0';

            /* Check two-character operator */
            if(isOperator(temp))
            {
                /* Read third character */
                next = fgetc(fptr);

                if(next != EOF)
                {
                    /*  */
                    temp[2] = next;
                    temp[3] = '\0';

                    /* Check three-character operator */
                    if(isOperator(temp))
                    {
                        /*  */
                        strcpy(token.lexeme, temp);
                    }
                    else
                    {
                        /* Push back third character */
                        ungetc(next, fptr);

                        /*  */
                        temp[2] = '\0';

                        /*  */
                        strcpy(token.lexeme, temp);
                    }
                }
                else
                {
                    /*  */
                    strcpy(token.lexeme, temp);
                }
            }
            else
            {
                /* Push back second character */
                ungetc(next, fptr);

                /*  */
                temp[1] = '\0';

                /*  */
                strcpy(token.lexeme, temp);
            }
        }
        else
        {
            /*  */
            strcpy(token.lexeme, temp);
        }
    }

    /*  */
    else
    {
        /*  */
        token.lexeme[0] = ch;
        token.lexeme[1] = '\0';
    }

    /*  */
    if (overflow)
    {
        /*  */
        token.type = UNKNOWN;
        return token;
    }

    /*  */
    categorizeToken(&token);

    return token;
}

/* Close the source file */
void closeLexer(void)
{
    if (fptr != NULL)
    {
        fclose(fptr);
        fptr = NULL;
    }
}