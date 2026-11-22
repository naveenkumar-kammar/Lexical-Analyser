#ifndef TOKEN_UTILS_H
#define TOKEN_UTILS_H

/*  */
#include "token.h"

/*  */
int isOperator(const char* str);

/*  */
int isSpecialCharacter(char ch);

/*  */
int isIdentifier(const char* str);

/*  */
int isConstant(const char* str);

/*  */
int isCharacterConstant(const char *str);

/*  */
int isStringLiteral(const char *str);

/*  */
void categorizeToken(Token* token);

/*  */
const char *getTokenTypeName(TokenType type);

#endif
