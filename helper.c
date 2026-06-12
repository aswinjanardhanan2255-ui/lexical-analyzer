/* Name        : Tharshini S
   Date        : 12-05-2026
   File Name   : helper.c
   Description : Token Verification Helper Functions  */

#include "lexical_analyzer.h"

// Access global variables from lexical_analyzer.c
extern const char *keywords[MAX_KEYWORDS];
extern const char *operators;
extern const char *specialCharacters;

extern char bracketStack[];
extern int stackTop;

// Check keyword
int isKeyword(const char *str)
{
    for(int i = 0; i < MAX_KEYWORDS; i++)
    {
        if(strcmp(str, keywords[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

// Check operator
int isOperator(const char *str)
{
    if(strchr(operators, str[0]) && strlen(str) == 1)
    {
        return 1;
    }

    return 0;
}

// Check special character
int isSpecialCharacter(char ch)
{
    if(strchr(specialCharacters, ch))
    {
        return 1;
    }

    return 0;
}

// Check constant
int isConstant(const char *str)
{
    int i = 0;
    int dotCount = 0;

    if(str[0] == '\0')
    {
        return 0;
    }

    while(str[i])
    {
        if(str[i] == '.')
        {
            dotCount++;
        }
        else if(!is_digit(str[i]))
        {
            return 0;
        }

        i++;
    }

    if(dotCount <= 1)
    {
        return 1;
    }

    return 0;
}

// Check identifier
int isIdentifier(const char *str)
{
    if(!(is_alpha(str[0]) || str[0] == '_'))
    {
        return 0;
    }

    for(int i = 1; str[i] != '\0'; i++)
    {
        if(!(is_alnum(str[i]) || str[i] == '_'))
        {
            return 0;
        }
    }

    return 1;
}

// Check alphabet
int is_alpha(char ch)
{
    if((ch >= 'A' && ch <= 'Z') ||
       (ch >= 'a' && ch <= 'z'))
    {
        return 1;
    }

    return 0;
}

// Check digit
int is_digit(int num)
{
    if(num >= '0' && num <= '9')
    {
        return 1;
    }

    return 0;
}

// Check alphanumeric
int is_alnum(char ch)
{
    if((ch >= 'A' && ch <= 'Z') ||
       (ch >= 'a' && ch <= 'z') ||
       (ch >= '0' && ch <= '9'))
    {
        return 1;
    }

    return 0;
}

// Push opening bracket
void push(char ch)
{
    bracketStack[++stackTop] = ch;
}

// Pop opening bracket
char pop(void)
{
    if(stackTop == -1)
    {
        return '\0';
    }

    return bracketStack[stackTop--];
}

// Check matching brackets
int brackets(char open, char close)
{
    return
        (open == '(' && close == ')') ||
        (open == '{' && close == '}') ||
        (open == '[' && close == ']');
}