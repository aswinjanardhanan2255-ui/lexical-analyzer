#include "lexical_analyzer.h"

// Keywords list
const char *keywords[MAX_KEYWORDS] =
{
    "int", "float", "return", "if", "else",
    "while", "for", "do", "break", "continue",
    "char", "double", "void", "switch", "case",
    "default", "const", "static", "sizeof", "struct"
};

// Operators and special characters
const char *operators = "+-*/%=!<>|&";
const char *specialCharacters = ",;{}()[]";

// Source file pointer
FILE *sourceFile;

// Bracket stack
char bracketStack[100];
int stackTop = -1;

// Open source file
void initializeLexer(const char *filename)
{
    sourceFile = fopen(filename, "r");

    if(sourceFile == NULL)
    {
        printf("Error: Cannot open file %s\n", filename);
    }
}

// Get next token
Token getNextToken(void)
{
    Token token;

    token.tok_str[0] = '\0';
    token.type = UNKNOWN;

    char currentChar;
    int index = 0;

    while((currentChar = fgetc(sourceFile)) != EOF)
    {
        // Ignore preprocessor directives
        if(currentChar == '#')
        {
            while((currentChar = fgetc(sourceFile)) != EOF &&
                  currentChar != '\n');

            continue;
        }

        // Ignore whitespace
        if(currentChar == ' ' ||
           currentChar == '\n' ||
           currentChar == '\t' ||
           currentChar == '\r')
        {
            continue;
        }

        // Identifier or keyword
        if(is_alpha(currentChar) || currentChar == '_')
        {
            token.tok_str[index++] = currentChar;

            while((currentChar = fgetc(sourceFile)) != EOF &&
                  (is_alnum(currentChar) || currentChar == '_'))
            {
                token.tok_str[index++] = currentChar;
            }

            token.tok_str[index] = '\0';

            if(currentChar != EOF)
            {
                fseek(sourceFile, -1, SEEK_CUR);
            }

            categorizeToken(&token);
            return token;
        }

        // Special characters
        else if(strchr(specialCharacters, currentChar))
        {
            if(currentChar == '(' ||
               currentChar == '{' ||
               currentChar == '[')
            {
                push(currentChar);
            }
            else if(currentChar == ')' ||
                    currentChar == '}' ||
                    currentChar == ']')
            {
                char openingBracket = pop();

                if(!brackets(openingBracket, currentChar))
                {
                    printf("Error: Expected matching bracket for %c but found %c\n",
                           openingBracket,
                           currentChar);
                }
            }

            token.tok_str[0] = currentChar;
            token.tok_str[1] = '\0';

            token.type = SPECIAL_CHARACTER;
            return token;
        }

        // Numbers
        else if(is_digit(currentChar))
        {
            token.tok_str[index++] = currentChar;

            while((currentChar = fgetc(sourceFile)) != EOF &&
                  (is_digit(currentChar) || currentChar == '.'))
            {
                token.tok_str[index++] = currentChar;
            }

            token.tok_str[index] = '\0';

            if(currentChar != EOF)
            {
                fseek(sourceFile, -1, SEEK_CUR);
            }

            categorizeToken(&token);
            return token;
        }

        // String literal
        else if(currentChar == '"')
        {
            token.tok_str[index++] = currentChar;

            while((currentChar = fgetc(sourceFile)) != EOF &&
                  currentChar != '"')
            {
                token.tok_str[index++] = currentChar;
            }

            token.tok_str[index++] = '"';
            token.tok_str[index] = '\0';

            token.type = STRING_LITERAL;
            return token;
        }

        // Character constant
        else if(currentChar == '\'')
        {
            token.tok_str[index++] = currentChar;

            while((currentChar = fgetc(sourceFile)) != EOF &&
                  currentChar != '\'')
            {
                token.tok_str[index++] = currentChar;
            }

            token.tok_str[index++] = '\'';
            token.tok_str[index] = '\0';

            token.type = CHAR_CONSTANT;
            return token;
        }

        // Comments or division operator
        else if(currentChar == '/')
        {
            char nextChar = fgetc(sourceFile);

            // Single-line comment
            if(nextChar == '/')
            {
                while((currentChar = fgetc(sourceFile)) != EOF &&
                      currentChar != '\n');

                continue;
            }

            // Multi-line comment
            else if(nextChar == '*')
            {
                char previous = 0;

                while((currentChar = fgetc(sourceFile)) != EOF)
                {
                    if(previous == '*' &&
                       currentChar == '/')
                    {
                        break;
                    }

                    previous = currentChar;
                }

                continue;
            }

            // Division operator
            else
            {
                fseek(sourceFile, -1, SEEK_CUR);

                token.tok_str[0] = '/';
                token.tok_str[1] = '\0';

                token.type = OPERATOR;
                return token;
            }
        }

        // Operators
        else if(strchr(operators, currentChar))
        {
            token.tok_str[0] = currentChar;
            token.tok_str[1] = '\0';

            token.type = OPERATOR;
            return token;
        }
    }

    return token;
}

// Categorize token
void categorizeToken(Token *token)
{
    if(isKeyword(token->tok_str))
    {
        token->type = KEYWORD;
    }
    else if(isIdentifier(token->tok_str))
    {
        token->type = IDENTIFIER;
    }
    else if(isOperator(token->tok_str))
    {
        token->type = OPERATOR;
    }
    else if(isSpecialCharacter(token->tok_str[0]))
    {
        token->type = SPECIAL_CHARACTER;
    }
    else if(isConstant(token->tok_str))
    {
        token->type = CONSTANT;
    }
    else
    {
        token->type = UNKNOWN;
    }
}