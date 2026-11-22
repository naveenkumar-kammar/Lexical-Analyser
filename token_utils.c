#include "token_utils.h"
#include "keyword.h"

/*  */
int isOperator(const char *str)
{
    /*  */
    int i, size;

    /*  */
    const char *operators[] = {"+", "-", "*", "/", "%", "=", "==", "!=", "<=", ">=", ">", "<", "++", "--", "&&", "||", "!", "&", "|",
                               "~", "^", "+=", "-=", "*=", "/=", "%=", "<<", ">>", "<<=", ">>=", "&=", "|=", "^=", "?", "->"};

    /*  */
    if (str == NULL)
    {
        return FAILURE;
    }

    /*  */
    size = sizeof(operators) / sizeof(operators[0]);

    /*  */
    for (i = 0; i < size; i++)
    {
        /*  */
        if (strcmp(str, operators[i]) == 0)
        {
            return SUCCESS;
        }
    }

    return FAILURE;
}

/*  */
int isSpecialCharacter(char ch)
{
    /*  */
    int i, size;

    /*  */
    const char special[] = {'!', '"', '#', '$', '%', '&', '\'', '(', ')', '*', '+', ',', '-', '.', '/', ':', ';', '<', '=', '>', '?',
                             '@', '[', '\\', ']', '^', '_', '`', '{', '|', '}', '~'};

    /*  */
    size = sizeof(special) / sizeof(special[0]);

    /*  */
    for(i=0; i<size; i++)
    {
        /*  */
        if(ch == special[i])
        {
            return SUCCESS;
        }
    }

    return FAILURE;
}

/*  */
int isIdentifier(const char* str)
{
    /*  */
    int i;

    /*  */
    if(str == NULL)
    {
        return FAILURE;
    }

    /*  */
    if (!isalpha((unsigned char)str[0]) && str[0] != '_')
    {
        return FAILURE;
    }

    /*  */
    for(i=1; str[i] != '\0'; i++)
    {
        /*  */
        if(!isalpha((unsigned char)str[i]) && !isdigit((unsigned char)str[i]) && str[i] != '_')
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}

/*  */
int isConstant(const char* str)
{
    /*  */
    int i, digit_count = 0, dot_count = 0;

    /*  */
    if(str == NULL || str[0] == '\0')
    {
        return FAILURE;
    }

    /*  */
    for(i=0; str[i] != '\0'; i++)
    {
        /*  */
        if(isdigit((unsigned char)str[i]))
        {
            /*  */
            digit_count++;
        }
        
        /*  */
        else if(str[i] == '.')
        {
            /*  */
            dot_count++;

            /*  */
            if(dot_count > 1)
            {
                return FAILURE;
            }
        }

        /*  */
        else
        {
            return FAILURE;
        }
    }

    /*  */
    if(digit_count > 0)
    {
        return SUCCESS;
    }
    else
    {
        return FAILURE;
    }
}

/*  */
int isCharacterConstant(const char *str)
{
    /*  */
    int len;

    /*  */
    if(str == NULL)
    {
        return FAILURE;
    }

    /*  */
    len = strlen(str);

    /*  */
    if(len < 3)
    {
        return FAILURE;
    }

    /*  */
    if(str[0] != '\'' || str[len - 1] != '\'')
    {
        return FAILURE;
    }

    /*  */
    if(len == 3 && (unsigned char)str[1] >= 32 && str[1] != 127)
    {
        return SUCCESS;
    }

    /*  */
    if(len == 4 && str[1] == '\\')
    {
        /*  */
        if (str[2] == 'n' || str[2] == 't' || str[2] == 'r' || str[2] == '\\' || str[2] == '\'' || str[2] == '\"' || str[2] == '0' || 
            str[2] == 'a' || str[2] == 'b' || str[2] == 'f' || str[2] == 'v' || str[2] == '?') 
        {
            return SUCCESS;
        } 
        else 
        {
            return FAILURE;
        }
    }

    return FAILURE;
}

/*  */
int isStringLiteral(const char *str)
{
    /*  */
    char ch;
    int len, i;

    /*  */
    if(str == NULL)
    {
        return FAILURE;
    }

    /*  */
    len = strlen(str);

    /*  */
    if(len < 2)
    {
        return FAILURE;
    }

    /*  */
    if(str[0] != '\"' || str[len - 1] != '\"')
    {
        return FAILURE;
    }

    /*  */
    for(i=1; i<len - 1; i++)
    {
        /*  */
        ch = str[i];

        /*  */
        if(ch == '\n' || ch == '\r')
        {
            return FAILURE;
        }

        /*  */
        if(ch == '\\')
        {
            /*  */
            i++;

            /*  */
            if(i >= len - 1)
            {
                return FAILURE;
            }

            /*  */
            if(str[i] != 'a' && str[i] != 'b' && str[i] != 'f' && str[i] != 'n' && str[i] != 'r' && str[i] != 't' && str[i] != 'v' && 
                str[i] != '\\' && str[i] != '\'' && str[i] != '"' && str[i] != '?' && str[i] != '0')
            {
                return FAILURE;
            }
        }
        
        /*  */
        else if(ch == '"')
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}

/*  */
void categorizeToken(Token* token)
{
    /*  */
    if(token == NULL)
    {
        return;
    }

    /*  */
    if(token->lexeme[0] == '#')
    {
        /*  */
        token->type = PREPROCESSOR;
        return;
    }

    /*  */
    else if(isKeyword(token->lexeme))
    {
        /*  */
        token->type = KEYWORD;
    }

    /*  */
    else if(isIdentifier(token->lexeme))
    {
        /*  */
        token->type = IDENTIFIER;
    }

    /*  */
    else if(isConstant(token->lexeme))
    {
        /*  */
        token->type = CONSTANT;
    }

    /*  */
    else if(token->lexeme[0] == '\'')
    {
        /*  */
        if(isCharacterConstant(token->lexeme))
        {
            /*  */
            token->type = CHARACTER_CONSTANT;
        }
        else
        {
            /*  */
            token->type = UNKNOWN;
        }
    }

    /*  */
    else if(token->lexeme[0] == '"')
    {
        /*  */
        if(isStringLiteral(token->lexeme))
        {
            /*  */
            token->type = STRING_LITERAL;
        }
        else
        {
            /*  */
            token->type = UNKNOWN;
        }
    }

    /*  */
    else if(isOperator(token->lexeme))
    {
        /*  */
        token->type = OPERATOR;
    }

    /*  */
    else if (token->lexeme[0] != '\0' && token->lexeme[1] == '\0' && isSpecialCharacter(token->lexeme[0]))
    {
        /*  */
        token->type = SPECIAL_CHARACTER;
    }

    /*  */
    else
    {
        /*  */
        token->type = UNKNOWN;
    }
}

/*  */
const char* getTokenTypeName(TokenType type)
{
    /*  */
    switch (type)
    {
        /*  */
        case KEYWORD:
            return "KEYWORD";

        /*  */
        case OPERATOR:
            return "OPERATOR";

        /*  */
        case SPECIAL_CHARACTER:
            return "SPECIAL_CHARACTER";

        /*  */
        case CONSTANT:
            return "CONSTANT";

        /*  */
        case CHARACTER_CONSTANT:
            return "CHARACTER_CONSTANT";

        /*  */
        case STRING_LITERAL:
            return "STRING_LITERAL";

        /*  */
        case IDENTIFIER:
            return "IDENTIFIER";

        /*  */
        case UNKNOWN:
            return "UNKNOWN";

        /*  */
        case PREPROCESSOR:
            return "PREPROCESSOR";

        /*  */
        case END_OF_FILE:
            return "END_OF_FILE";

        /*  */
        default:
            return "INVALID";
    }
}