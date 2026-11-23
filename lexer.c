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

/* Retrieve the next token from the source file */
Token getNextToken(void)
{
    /* Declare token-scanning state variables */
    int ch, i = 0;
    Token token;
    int is_number = 0;
    int overflow = 0;

    /* Check whether the source file is initialized */
    if (fptr == NULL)
    {
        /* Return the end-of-file token */
        token.type = END_OF_FILE;
        return token;
    }

/* Start scanning for the next token */
next_token:

    /* Reset token variables */
    i = 0;
    is_number = 0;
    overflow = 0;

    /* Reset the token before scanning */
    token.lexeme[0] = '\0';
    token.type = UNKNOWN;

    /* Read next character */
    ch = fgetc(fptr);

    /* Skip whitespace before scanning a token */
    while (ch != EOF && isspace((unsigned char)ch))
    {
        ch = fgetc(fptr);
    }

    /* Check whether the end of the input has been reached */
    if (ch == EOF)
    {
        /* Return the end-of-file token */
        token.type = END_OF_FILE;
        return token;
    }

    /* Check whether the token begins with a digit */
    if (isdigit((unsigned char)ch))
    {
        /* Mark the token for numeric scanning */
        is_number = 1;
    }

    /* Handle a dot or a leading-dot numeric constant */
    else if (ch == '.')
    {
        /* Read the character following the dot */
        int next = fgetc(fptr);

        /* Check for an ellipsis sequence */
        if (next == '.')
        {
            /* Read the third character for ellipsis detection */
            int third = fgetc(fptr);

            /* Confirm the three-dot sequence */
            if (third == '.')
            {
                /* Store the ellipsis lexeme */
                strcpy(token.lexeme, "...");
            }

            /* Handle the remaining token-scanning case */
            else
            {
                /* Return the lookahead character to the input stream */
                if (third != EOF)
                {
                    /* Return the lookahead character to the input stream */
                    ungetc(third, fptr);
                }

                /* Return the lookahead character to the input stream */
                ungetc(next, fptr);

                /* Reset the token before scanning */
                token.lexeme[0] = ch;
                token.lexeme[1] = '\0';
            }
        }

        /* Check whether the dot begins a floating constant */
        else if (next != EOF && isdigit((unsigned char)next))
        {
            /* Mark the token for numeric scanning */
            is_number = 1;

            /* Return the lookahead character to the input stream */
            ungetc(next, fptr);
        }

        /* Handle the remaining token-scanning case */
        else
        {
            /* Check the required condition */
            if (next != EOF)
            {
                /* Return the lookahead character to the input stream */
                ungetc(next, fptr);
            }

            /* Reset the token before scanning */
            token.lexeme[0] = ch;
            token.lexeme[1] = '\0';
        }
    }

    /* Check whether the token begins with an identifier */
    if (isalpha((unsigned char)ch) || ch == '_')
    {
        /* Read the remaining identifier characters */
        while (ch != EOF && (isalnum((unsigned char)ch) || ch == '_'))
        {
            /* Check available space in the token buffer */
            if (i < MAX_TOKEN_SIZE - 1)
            {
                /* Append the current character to the token */
                token.lexeme[i++] = ch;
            }

            /* Handle the remaining token-scanning case */
            else
            {
                /* Mark the token as exceeding the buffer limit */
                overflow = 1;
            }

            /* Read the next character from the source file */
            ch = fgetc(fptr);
        }

        /* Check whether a lookahead character was read */
        if (ch != EOF)
        {
            /* Return the lookahead character to the input stream */
            ungetc(ch, fptr);
        }

        /* Terminate the token lexeme */
        token.lexeme[i] = '\0';
    }

    /* Scan a numeric constant */
    else if (is_number)
    {
        /* Track the previous character during numeric scanning */
        int prev = ch;

        /* Scan complete numeric constant */
        while (ch != EOF)
        {
            /* Accept the next character of the numeric token */
            if (isalnum((unsigned char)ch) || ch == '_' || ch == '.')
            {
                /* Store numeric character */
                if (i < MAX_TOKEN_SIZE - 1)
                {
                    /* Append the current character to the token */
                    token.lexeme[i++] = ch;
                }

                /* Handle the remaining token-scanning case */
                else
                {
                    /* Mark the token as exceeding the buffer limit */
                    overflow = 1;
                }

                /* Document the next step in the current operation */
                prev = ch;

                /* Read the next character from the source file */
                ch = fgetc(fptr);
            }

            /* Handle exponent sign */
            else if ((ch == '+' || ch == '-') && (((prev == 'e' || prev == 'E') && !(token.lexeme[0] == '0' && (token.lexeme[1] == 'x' || 
                        token.lexeme[1] == 'X'))) || ((prev == 'p' || prev == 'P') && token.lexeme[0] == '0' && (token.lexeme[1] == 'x' || 
                        token.lexeme[1] == 'X'))))
            {
                /* Store exponent sign */
                if (i < MAX_TOKEN_SIZE - 1)
                {
                    /* Append the current character to the token */
                    token.lexeme[i++] = ch;
                }

                /* Handle the remaining token-scanning case */
                else
                {
                    /* Mark the token as exceeding the buffer limit */
                    overflow = 1;
                }

                /* Document the next step in the current operation */
                prev = ch;

                /* Read the next character from the source file */
                ch = fgetc(fptr);
            }

            /* Handle the remaining token-scanning case */
            else
            {
                break;
            }
        }

        /* Push back delimiter character */
        if (ch != EOF)
        {
            /* Return the lookahead character to the input stream */
            ungetc(ch, fptr);
        }

        /* Terminate lexeme */
        token.lexeme[i] = '\0';
    }

    /* Scan a character constant */
    else if (ch == '\'')
    {
        /* Declare the character lookahead variable */
        int next;
        int escaped = 0;

        /* Store opening quote */
        token.lexeme[i++] = ch;

        /* Read characters until closing quote, newline or EOF */
        while ((next = fgetc(fptr)) != EOF && next != '\n')
        {
            /* Store character */
            if (i < MAX_TOKEN_SIZE - 1)
            {
                /* Append a character to the literal */
                token.lexeme[i++] = next;
            }
            else
            {
                /* Mark the token as exceeding the buffer limit */
                overflow = 1;
            }

            /* Handle escape sequence */
            if (escaped)
            {
                /* Reset the escape-state flag */
                escaped = 0;
            }

            /* Detect the start of an escape sequence */
            else if (next == '\\')
            {
                /* Set the escape-state flag */
                escaped = 1;
            }

            /* Check for the closing character-constant delimiter */
            else if (next == '\'')
            {
                break;
            }
        }

        /* Recover from a sequence of three consecutive single quotes */
        if (i == 2 && next == '\'')
        {
            int lookahead = fgetc(fptr);

            if (lookahead == '\'')
            {
                /* Include the extra quote in the malformed character token */
                token.lexeme[i++] = lookahead;
                token.lexeme[i] = '\0';
                token.type = UNKNOWN;
                return token;
            }
            else if (lookahead != EOF)
            {
                /* Return the lookahead character to the input stream */
                ungetc(lookahead, fptr);
            }
        }

        /* Push back newline */
        if (next == '\n')
        {
            /* Return the lookahead character to the input stream */
            ungetc(next, fptr);
        }

        /* Terminate lexeme */
        token.lexeme[i] = '\0';
    }

    /* Scan a string literal */
    else if (ch == '"')
    {
        /* Declare the character lookahead variable */
        int next;
        int escaped = 0;

        /* Store opening double quote */
        token.lexeme[i++] = ch;

        /* Read characters until closing quote, newline or EOF */
        while ((next = fgetc(fptr)) != EOF && next != '\n')
        {
            /* Check available space in the token buffer */
            if (i < MAX_TOKEN_SIZE - 1)
            {
                /* Append a character to the literal */
                token.lexeme[i++] = next;
            }
            else
            {
                /* Mark the token as exceeding the buffer limit */
                overflow = 1;
            }

            /* Handle escape sequence */
            if (escaped)
            {
                /* Reset the escape-state flag */
                escaped = 0;
            }

            /* Detect the start of an escape sequence */
            else if (next == '\\')
            {
                /* Set the escape-state flag */
                escaped = 1;
            }

            /* Handle the remaining token-scanning case */
            else if (next == '"')
            {
                break;
            }
        }

        /* Push back newline */
        if (next == '\n')
        {
            /* Return the lookahead character to the input stream */
            ungetc(next, fptr);
        }

        /* Terminate lexeme */
        token.lexeme[i] = '\0';
    }

    /* Scan a preprocessor marker or token-pasting operator */
    else if (ch == '#')
    {
        /* Declare the character lookahead variable */
        int next;

        /* Read the next character from the source file */
        next = fgetc(fptr);

        /* Check for the token-pasting operator */
        if (next == '#')
        {
            /* Document the next step in the current operation */
            strcpy(token.lexeme, "##");
        }

        /* Handle the remaining token-scanning case */
        else
        {
            /* Check the required condition */
            if (next != EOF)
            {
                /* Return the lookahead character to the input stream */
                ungetc(next, fptr);
            }

            /* Store '#' in token.lexeme */
            token.lexeme[i++] = ch;

            /* Read next character */
            next = fgetc(fptr);

            /* Skip any whitespace between '#' and the directive keyword */
            while (next == ' ' || next == '\t')
            {
                /* Read the next character from the source file */
                next = fgetc(fptr);
            }

            /* Store alphabetic characters following '#' */
            while (next != EOF && (isalnum((unsigned char)next) || next == '_'))
            {
                /* Check available space in the token buffer */
                if (i < MAX_TOKEN_SIZE - 1)
                {
                    /* Append a character to the literal */
                    token.lexeme[i++] = next;
                }

                /* Handle the remaining token-scanning case */
                else
                {
                    /* Mark the token as exceeding the buffer limit */
                    overflow = 1;
                }

                /* Read the next character from the source file */
                next = fgetc(fptr);
            }

            /* Push back next character if it is not EOF */
            if (next != EOF)
            {
                /* Return the lookahead character to the input stream */
                ungetc(next, fptr);
            }

            /* Terminate token.lexeme */
            token.lexeme[i] = '\0';
        }
    }

    /* Check for comments or division operators */
    else if (ch == '/')
    {
        /* Declare the character lookahead variable */
        int next;

        /* Read the next character from the source file */
        next = fgetc(fptr);

        /* Detect a single-line comment */
        if (next == '/')
        {
            /* Consume all characters until newline or EOF */
            while (next != '\n' && next != EOF)
            {
                /* Read the next character from the source file */
                next = fgetc(fptr);
            }

            /* Continue scanning for the next token */
            goto next_token;
        }

        /* Detect a multi-line comment */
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

            /* Read the next character inside the comment */
            curr = fgetc(fptr);

            /* Scan until the multi-line comment closes */
            while (curr != EOF)
            {
                /* Check for the closing comment delimiter */
                if (prev == '*' && curr == '/')
                {
                    /* Comment has ended */
                    break;
                }

                /* Update the previous comment character */
                prev = curr;

                /* Read the next character inside the comment */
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

        /* Recognize the division-assignment operator */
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
                /* Return the lookahead character to the input stream */
                ungetc(next, fptr);
            }

            /* Store '/' as an operator */
            token.lexeme[i++] = ch;
            token.lexeme[i] = '\0';
        }
    }

    /* Check whether the character begins an operator */
    else if (isOperator((char[]){ch, '\0'}))
    {
        /* Declare storage for a multi-character operator */
        char temp[4];
        int next;

        /* Store first character */
        temp[0] = ch;
        temp[1] = '\0';

        /* Read second character */
        next = fgetc(fptr);

        if (next != EOF)
        {
            /* Append the second operator character */
            temp[1] = next;
            temp[2] = '\0';

            /* Check two-character operator */
            if (isOperator(temp))
            {
                /* Read third character */
                next = fgetc(fptr);

                if (next != EOF)
                {
                    /* Append the third operator character */
                    temp[2] = next;
                    temp[3] = '\0';

                    /* Check three-character operator */
                    if (isOperator(temp))
                    {
                        /* Store the recognized operator lexeme */
                        strcpy(token.lexeme, temp);
                    }
                    else
                    {
                        /* Push back third character */
                        ungetc(next, fptr);

                        /* Terminate the two-character operator candidate */
                        temp[2] = '\0';

                        /* Store the recognized operator lexeme */
                        strcpy(token.lexeme, temp);
                    }
                }
                else
                {
                    /* Store the recognized operator lexeme */
                    strcpy(token.lexeme, temp);
                }
            }
            else
            {
                /* Push back second character */
                ungetc(next, fptr);

                /* Reduce the candidate to a single-character operator */
                temp[1] = '\0';

                /* Store the recognized operator lexeme */
                strcpy(token.lexeme, temp);
            }
        }
        else
        {
            /* Store the recognized operator lexeme */
            strcpy(token.lexeme, temp);
        }
    }

    /* Handle the remaining token-scanning case */
    else
    {
        /* Reset the token before scanning */
        token.lexeme[0] = ch;
        token.lexeme[1] = '\0';
    }

    /* Check whether the token exceeded the buffer limit */
    if (overflow)
    {
        /* Classify an oversized token as unknown */
        token.type = UNKNOWN;
        return token;
    }

    /* Determine the token category */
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