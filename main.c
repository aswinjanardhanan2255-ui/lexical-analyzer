#include "lexical_analyzer.h"

extern char bracketStack[];
extern int stackTop;

// Token frequency storage
TokenCount tokenList[MAX_UNIQUE_TOKENS];
int tokenCount = 0;

// Update token frequency
void updateTokenCount(const char *token)
{
    for(int i = 0; i < tokenCount; i++)
    {
        if(strcmp(tokenList[i].token, token) == 0)
        {
            tokenList[i].count++;
            return;
        }
    }

    strcpy(tokenList[tokenCount].token, token);
    tokenList[tokenCount].count = 1;
    tokenCount++;
}

// Print token frequency table
void printTokenFrequency(void)
{
    printf("\n");
    printf("========================================\n");
    printf("         TOKEN FREQUENCY TABLE\n");
    printf("========================================\n");

    for(int i = 0; i < tokenCount; i++)
    {
        printf("%-20s %d\n",
               tokenList[i].token,
               tokenList[i].count);
    }
}

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if(argc < 2)
    {
        printf("Usage:\n");
        printf("./a.exe input/example1.c\n");
        printf("./a.exe input/example2.c\n");
        return 1;
    }

    // Open source file
    initializeLexer(argv[1]);

    Token token;

    printf("\n");
    printf("========================================\n");
    printf("         LEXICAL ANALYZER OUTPUT\n");
    printf("========================================\n\n");

    // Read tokens until EOF
    while((token = getNextToken()).type != UNKNOWN)
    {
        // Update frequency count
        updateTokenCount(token.tok_str);

        switch(token.type)
        {
            case KEYWORD:
                printf("Keyword            : %s\n",
                       token.tok_str);
                break;

            case IDENTIFIER:
                printf("Identifier         : %s\n",
                       token.tok_str);
                break;

            case OPERATOR:
                printf("Operator           : %s\n",
                       token.tok_str);
                break;

            case SPECIAL_CHARACTER:
                printf("Special Character  : %s\n",
                       token.tok_str);
                break;

            case CONSTANT:
                printf("Constant           : %s\n",
                       token.tok_str);
                break;

            case STRING_LITERAL:
                printf("String Literal     : %s\n",
                       token.tok_str);
                break;

            case CHAR_CONSTANT:
                printf("Character Constant : %s\n",
                       token.tok_str);
                break;

            default:
                break;
        }
    }

    // Check for unclosed brackets
    if(stackTop != -1)
    {
        printf("\n");
        printf("Error: Unclosed brackets found : ");

        while(stackTop != -1)
        {
            printf("%c ",
                   bracketStack[stackTop--]);
        }

        printf("\n");
    }

    // Display token frequency table
    printTokenFrequency();

    return 0;
}

