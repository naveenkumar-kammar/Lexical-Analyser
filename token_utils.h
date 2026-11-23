#ifndef TOKEN_UTILS_H
#define TOKEN_UTILS_H

/* Include the shared token definitions */
#include "token.h"

/* Declare the operator validation function */
int isOperator(const char *str);

/* Declare the special-character validation function */
int isSpecialCharacter(char ch);

/* Declare the identifier validation function */
int isIdentifier(const char *str);

/* Declare the constant validation function */
int isConstant(const char *str);

/* Declare the floating-constant validation function */
int isFloatingConstant(const char *str);

/* Declare the character-constant validation function */
int isCharacterConstant(const char *str);

/* Declare the string-literal validation function */
int isStringLiteral(const char *str);

/* Check whether the token is a valid preprocessor directive name */
int isPreprocessor(const char *str);

/* Declare the token classification function */
void categorizeToken(Token *token);

/* Declare the token type name lookup function */
const char *getTokenTypeName(TokenType type);

#endif
