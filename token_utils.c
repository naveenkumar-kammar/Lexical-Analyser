#include "token_utils.h"
#include "keyword.h"

/* Check whether a string is a supported operator */
int isOperator(const char *str)
{
    /* Declare variables for list traversal */
    int i, size;

    /* Document the next step in the current operation */
    const char *operators[] = {"+", "-", "*", "/", "%", "=", "==", "!=", "<=", ">=", ">", "<", "++", "--", "&&", "||", "!", "&", "|",
                               "~", "^", "+=", "-=", "*=", "/=", "%=", "<<", ">>", "<<=", ">>=", "&=", "|=", "^=", "?", "->", "##"};

    /* Reject a NULL input string */
    if (str == NULL)
    {
        return FAILURE;
    }

    /* Determine the number of entries in the list */
    size = sizeof(operators) / sizeof(operators[0]);

    /* Search the supported directive list */
    for (i = 0; i < size; i++)
    {
        /* Compare the input with the supported list entry */
        if (strcmp(str, operators[i]) == 0)
        {
            return SUCCESS;
        }
    }

    return FAILURE;
}

/* Check whether a character is a special character */
int isSpecialCharacter(char ch)
{
    /* Declare variables for list traversal */
    int i, size;

    /* Document the next step in the current operation */
    const char special[] = {'(', ')', '[', ']', '{', '}', ',', ';', ':', '.'};

    /* Determine the number of entries in the list */
    size = sizeof(special) / sizeof(special[0]);

    /* Search the supported directive list */
    for (i = 0; i < size; i++)
    {
        /* Check the required condition */
        if (ch == special[i])
        {
            return SUCCESS;
        }
    }

    return FAILURE;
}

/* Validate the format of an identifier */
int isIdentifier(const char *str)
{
    /* Declare the required local variable */
    int i;

    /* Reject a NULL input string */
    if (str == NULL)
    {
        return FAILURE;
    }

    /* Check the first character of the identifier */
    if (!isalpha((unsigned char)str[0]) && str[0] != '_')
    {
        return FAILURE;
    }

    /* Validate the remaining identifier characters */
    for (i = 1; str[i] != '\0'; i++)
    {
        /* Check the first character of the identifier */
        if (!isalpha((unsigned char)str[i]) && !isdigit((unsigned char)str[i]) && str[i] != '_')
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}

/* Check whether the integer suffix is valid */
static int isIntegerSuffix(const char *str)
{
    /* Initialize the validation index */
    int i = 0;
    char ch;

    /* Check unsigned suffix */
    if (str[i] == 'u' || str[i] == 'U')
    {
        i++;
    }

    /* Check long suffix */
    if (str[i] == 'l' || str[i] == 'L')
    {
        /* Read the current character from the string */
        ch = str[i];
        i++;

        /* Check long long suffix */
        if (str[i] == ch)
        {
            i++;
        }
    }

    /* Check unsigned suffix after long suffix */
    else if (i == 0 && (str[i] == 'l' || str[i] == 'L'))
    {
        /* Read the current character from the string */
        ch = str[i];
        i++;

        /* Check for a repeated long suffix */
        if (str[i] == ch)
        {
            i++;
        }
    }

    /* Handle an integer constant without a suffix */
    if (i == 0)
    {
        /* Return the result of the operation */
        return (*str == '\0') ? SUCCESS : FAILURE;
    }

    /* Check for an unsigned integer suffix */
    if (str[i] == 'u' || str[i] == 'U')
    {
        /* Prevent a repeated unsigned suffix */
        if (str[i - 1] == 'u' || str[i - 1] == 'U')
        {
            return FAILURE;
        }

        i++;
    }

    /* Return the result of the operation */
    return (str[i] == '\0') ? SUCCESS : FAILURE;
}

/* Check whether the integer constant is valid */
static int isIntegerConstant(const char *str)
{
    /* Initialize the validation index */
    int i = 0;

    /* Reject a NULL input string */
    if (str == NULL || str[0] == '\0')
    {
        return FAILURE;
    }

    /* Hexadecimal integer constant */
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X'))
    {
        /* Document the next step in the current operation */
        i = 2;

        /* Require at least one hexadecimal digit */
        if (!isxdigit((unsigned char)str[i]))
        {
            return FAILURE;
        }

        /* Read all hexadecimal digits */
        while (isxdigit((unsigned char)str[i]))
        {
            i++;
        }
    }

    /* Octal integer constant */
    else if (str[0] == '0' && isdigit((unsigned char)str[1]))
    {
        i = 1;

        /* Read all octal digits */
        while (str[i] >= '0' && str[i] <= '7')
        {
            i++;
        }

        /* Reject digits that are invalid in an octal constant */
        if (isdigit((unsigned char)str[i]))
        {
            return FAILURE;
        }
    }

    /* Decimal integer constant */
    else
    {
        /* Check the required condition */
        if (!isdigit((unsigned char)str[i]))
        {
            return FAILURE;
        }

        /* Read all decimal digits */
        while (isdigit((unsigned char)str[i]))
        {
            /* Advance past the escape marker */
            i++;
        }
    }

    /* Validate the remaining integer suffix */
    return isIntegerSuffix(&str[i]);
}

/* Check whether the floating constant is valid */
int isFloatingConstant(const char *str)
{
    /* Initialize the validation index */
    int i = 0;
    int digit_count = 0;
    int dot_count = 0;
    int exponent_count = 0;
    int len;

    /* Reject a NULL input string */
    if (str == NULL || str[0] == '\0')
    {
        return FAILURE;
    }

    /* Determine the length of the floating constant */
    len = strlen(str);

    /* Remove floating suffix */
    if (str[len - 1] == 'f' || str[len - 1] == 'F' ||
        str[len - 1] == 'l' || str[len - 1] == 'L')
    {
        /* Exclude the floating-point suffix from validation */
        len--;
    }

    /* Check digits before decimal point */
    while (i < len && isdigit((unsigned char)str[i]))
    {
        /* Document the next step in the current operation */
        digit_count++;
        i++;
    }

    /* Check decimal point */
    if (i < len && str[i] == '.')
    {
        /* Record the decimal point */
        dot_count++;
        i++;

        /* Check digits after decimal point */
        while (i < len && isdigit((unsigned char)str[i]))
        {
            /* Document the next step in the current operation */
            digit_count++;
            i++;
        }
    }

    /* At least one digit is required */
    if (digit_count == 0)
    {
        return FAILURE;
    }

    /* Check exponent */
    if (i < len && (str[i] == 'e' || str[i] == 'E'))
    {
        /* Record the exponent */
        exponent_count++;
        i++;

        /* Optional exponent sign */
        if (i < len && (str[i] == '+' || str[i] == '-'))
        {
            i++;
        }

        /* At least one exponent digit is required */
        if (i >= len || !isdigit((unsigned char)str[i]))
        {
            return FAILURE;
        }

        /* Read digits in the numeric portion */
        while (i < len && isdigit((unsigned char)str[i]))
        {
            i++;
        }
    }

    /* Entire string must be consumed */
    if (i == len && (dot_count > 0 || exponent_count > 0))
    {
        return SUCCESS;
    }

    return FAILURE;
}

/* Check whether the constant is valid */
int isConstant(const char *str)
{
    /* Check both supported numeric constant formats */
    if (isIntegerConstant(str) || isFloatingConstant(str))
    {
        return SUCCESS;
    }

    return FAILURE;
}

/* Validate a character constant */
int isCharacterConstant(const char *str)
{
    /* Declare the input length variable */
    int len;

    /* Reject a NULL input string */
    if (str == NULL)
    {
        return FAILURE;
    }

    /* Determine the length of the floating constant */
    len = strlen(str);

    /* Require an opening quote, content, and closing quote */
    if (len < 3)
    {
        return FAILURE;
    }

    /* Check the opening and closing quote characters */
    if (str[0] != '\'' || str[len - 1] != '\'')
    {
        return FAILURE;
    }

    /* Check for a single ordinary character */
    if (len == 3 && (unsigned char)str[1] >= 32 && str[1] != 127)
    {
        return SUCCESS;
    }

    /* Check for a supported one-character escape sequence */
    if (len == 4 && str[1] == '\\')
    {
        /* Validate the escape character */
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

/* Validate a string literal */
int isStringLiteral(const char *str)
{
    /* Declare storage for the suffix character */
    char ch;
    int len, i;

    /* Reject a NULL input string */
    if (str == NULL)
    {
        return FAILURE;
    }

    /* Determine the length of the floating constant */
    len = strlen(str);

    /* Require at least the opening and closing quotation marks */
    if (len < 2)
    {
        return FAILURE;
    }

    /* Check the opening and closing quote characters */
    if (str[0] != '\"' || str[len - 1] != '\"')
    {
        return FAILURE;
    }

    /* Validate the remaining identifier characters */
    for (i = 1; i < len - 1; i++)
    {
        /* Read the current character from the string */
        ch = str[i];

        /* Reject newline characters inside the string literal */
        if (ch == '\n' || ch == '\r')
        {
            return FAILURE;
        }

        /* Check the escape sequence in the string */
        if (ch == '\\')
        {
            /* Advance past the escape marker */
            i++;

            /* Require at least one exponent digit */
            if (i >= len - 1)
            {
                return FAILURE;
            }

            /* Validate the supported string escape character */
            if (str[i] != 'a' && str[i] != 'b' && str[i] != 'f' && str[i] != 'n' && str[i] != 'r' && str[i] != 't' && str[i] != 'v' &&
                str[i] != '\\' && str[i] != '\'' && str[i] != '"' && str[i] != '?' && str[i] != '0')
            {
                return FAILURE;
            }
        }

        /* Reject an unescaped quotation mark inside the string */
        else if (ch == '"')
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}

/* Check whether the token is a valid preprocessor directive name */
int isPreprocessor(const char *str)
{
    /* Declare variables for list traversal */
    int i, size;

    /* List the supported preprocessor directives */
    const char *directives[] = {"#include", "#define", "#undef", "#if", "#ifdef", "#ifndef", "#elif", "#else", "#endif", "#line", "#error",
                                "#pragma"};

    /* Reject a NULL input string */
    if (str == NULL)
    {
        return FAILURE;
    }

    /* Get the number of supported directives */
    size = sizeof(directives) / sizeof(directives[0]);

    /* Search the supported directive list */
    for (i = 0; i < size; i++)
    {
        /* Compare the input with the supported list entry */
        if (strcmp(str, directives[i]) == 0)
        {
            return SUCCESS;
        }
    }

    /* Return failure when validation does not succeed */
    return FAILURE;
}

/* Assign the appropriate category to a token */
void categorizeToken(Token *token)
{
    /* Ignore a NULL token pointer */
    if (token == NULL)
    {
        return;
    }

    /* Identify a preprocessor directive */
    if (isPreprocessor(token->lexeme))
    {
        /* Assign the preprocessor token category */
        token->type = PREPROCESSOR;
        return;
    }

    /* Check whether the token is a keyword */
    else if (isKeyword(token->lexeme))
    {
        /* Assign the keyword token category */
        token->type = KEYWORD;
    }

    /* Check whether the token is an identifier */
    else if (isIdentifier(token->lexeme))
    {
        /* Assign the identifier token category */
        token->type = IDENTIFIER;
    }

    /* Check whether the token is a numeric constant */
    else if (isConstant(token->lexeme))
    {
        /* Distinguish floating-point constants from integers */
        if (isFloatingConstant(token->lexeme))
        {
            /* Assign the floating-point token category */
            token->type = FLOATING_CONSTANT;
        }

        /* Handle the remaining case */
        else
        {
            /* Assign the integer token category */
            token->type = INTEGER_CONSTANT;
        }
    }

    /* Check whether the token is a character constant */
    else if (token->lexeme[0] == '\'')
    {
        /* Validate the character constant */
        if (isCharacterConstant(token->lexeme))
        {
            /* Assign the character-constant category */
            token->type = CHARACTER_CONSTANT;
        }
        else
        {
            /* Mark the token as unknown */
            token->type = UNKNOWN;
        }
    }

    /* Check whether the token is a string literal */
    else if (token->lexeme[0] == '"')
    {
        /* Validate the string literal */
        if (isStringLiteral(token->lexeme))
        {
            /* Assign the string-literal category */
            token->type = STRING_LITERAL;
        }
        else
        {
            /* Mark the token as unknown */
            token->type = UNKNOWN;
        }
    }

    /* Check whether the token is an operator */
    else if (isOperator(token->lexeme))
    {
        /* Assign the operator token category */
        token->type = OPERATOR;
    }

    /* Check whether the token is a special character */
    else if (token->lexeme[0] != '\0' && token->lexeme[1] == '\0' && isSpecialCharacter(token->lexeme[0]))
    {
        /* Assign the special-character category */
        token->type = SPECIAL_CHARACTER;
    }

    /* Handle the remaining case */
    else
    {
        /* Mark the token as unknown */
        token->type = UNKNOWN;
    }
}

/* Return the display name for a token category */
const char *getTokenTypeName(TokenType type)
{
    /* Select the name corresponding to the token category */
    switch (type)
    {
    /* Handle the corresponding token category */
    case KEYWORD:
        return "KEYWORD";

    /* Handle the corresponding token category */
    case OPERATOR:
        return "OPERATOR";

    /* Handle the corresponding token category */
    case SPECIAL_CHARACTER:
        return "SPECIAL_CHARACTER";

    /* Handle the corresponding token category */
    case INTEGER_CONSTANT:
        return "INTEGER_CONSTANT";

    /* Handle the corresponding token category */
    case FLOATING_CONSTANT:
        return "FLOATING_CONSTANT";

    /* Handle the corresponding token category */
    case CHARACTER_CONSTANT:
        return "CHARACTER_CONSTANT";

    /* Handle the corresponding token category */
    case STRING_LITERAL:
        return "STRING_LITERAL";

    /* Handle the corresponding token category */
    case IDENTIFIER:
        return "IDENTIFIER";

    /* Handle the corresponding token category */
    case UNKNOWN:
        return "UNKNOWN";

    /* Handle the corresponding token category */
    case PREPROCESSOR:
        return "PREPROCESSOR";

    /* Handle the corresponding token category */
    case END_OF_FILE:
        return "END_OF_FILE";

    /* Handle any remaining token category */
    default:
        return "INVALID";
    }
}