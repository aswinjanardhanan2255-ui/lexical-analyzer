#ifndef LEXICAL_ANALYZER_H
#define LEXICAL_ANALYZER_H

#include <stdio.h>
#include <string.h>

#define MAX_KEYWORDS 20
#define MAX_TOKEN_SIZE 100
#define MAX_UNIQUE_TOKENS 500

// Token types
typedef enum
{
    KEYWORD,
    OPERATOR,
    SPECIAL_CHARACTER,
    CONSTANT,
    STRING_LITERAL,
    CHAR_CONSTANT,
    IDENTIFIER,
    UNKNOWN
} TokenType;

// Token structure
typedef struct
{
    char tok_str[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

// Token frequency structure
typedef struct
{
    char token[MAX_TOKEN_SIZE];
    int count;
} TokenCount;

// Lexer functions
void initializeLexer(const char *filename);
Token getNextToken(void);
void categorizeToken(Token *token);

// Helper functions
int isKeyword(const char *str);
int isOperator(const char *str);
int isSpecialCharacter(char ch);
int isConstant(const char *str);
int isIdentifier(const char *str);

int is_alnum(char ch);
int is_alpha(char ch);
int is_digit(int num);

// Bracket functions
void push(char ch);
char pop(void);
int brackets(char open, char close);

// Token frequency functions
void updateTokenCount(const char *token);
void printTokenFrequency(void);

#endif