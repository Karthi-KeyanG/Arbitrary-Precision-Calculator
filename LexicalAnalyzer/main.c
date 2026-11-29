/*
Name                : Karthikeyan .G
Class               : 26015C
Start Date          : 01/10/2026
End Date            : 04/10/2026
Project Name        : Lexical Analyzer

Project Description :
 The Lexical Analyzer is a C-based application that reads a C program.
 It separates the different parts of the program into meaningful groups.
 This makes the program easier to understand and analyze.

FEATURES

1. Token Identification
   Identifies keywords, identifiers, operators, constants, and
   special characters.

2. Constant Handling
   Supports integer, decimal, character, and string constants
   with escape sequences.

3. Comment Handling
   Skips single-line and multi-line comments.

4. Array Handling
   Identifies array names, brackets, and index values as tokens.

5. Preprocessor Handling
   Skips preprocessor lines such as #include.

6. Token Display
   Displays the token number, lexeme, and token type in a
   formatted table.

7. Help Option
   Provides usage, compilation, and execution information.
*/


#include <stdio.h>
#include <string.h>
#include "lexer.h"

// Compile:
// gcc main.c lexer.c -o lexer

// Run:
// ./lexer input.c

void printHelp()
{
    printf("\n");
    printf("===========================================================\n");
    printf("                    LEXICAL ANALYZER\n");
    printf("===========================================================\n");

    printf("\n");
    printf("Usage:\n");
    printf("  ./lexer <filename>\n");

    printf("\n");
    printf("Options:\n");
    printf("  -h, --help, -help    Show this help message\n");

    printf("\n");
    printf("Examples:\n");
    printf("  ./lexer input.c\n");

    printf("\n");
    printf("Compile:\n");
    printf("  gcc main.c lexer.c -o lexer\n");

    printf("\n");
    printf("===========================================================\n");
    printf("\n");
}

const char *getTokenTypeName(TokenType type)
{
    switch (type)
    {
        case KEYWORD:
            return "KEYWORD";

        case OPERATOR:
            return "OPERATOR";

        case SPECIAL_CHARACTER:
            return "SPECIAL_CHARACTER";

        case CONSTANT:
            return "CONSTANT";

        case IDENTIFIER:
            return "IDENTIFIER";

        default:
            return "UNKNOWN";
    }
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printHelp();
        return 1;
    }

    if (strcmp(argv[1], "-h") == 0 ||
        strcmp(argv[1], "--help") == 0 ||
        strcmp(argv[1], "-help") == 0)
    {
        printHelp();
        return 0;
    }

    initializeLexer(argv[1]);

    Token token;
    int count = 0;

    printf("\n");
    printf("===========================================================\n");
    printf("                     LEXICAL ANALYZER\n");
    printf("===========================================================\n");
    printf("\n");

    printf(" %-7s %-22s %-25s\n\n", "No.", "Lexeme", "Type");
    printf("-----------------------------------------------------------\n");

    while ((token = getNextToken()).type != UNKNOWN)
    {
        count++;

        printf(" %-7d %-22s %-25s\n",
               count,
               token.lexeme,
               getTokenTypeName(token.type));
    }

    printf("-----------------------------------------------------------\n");
    printf("\n");
    printf(" Total Tokens: %d\n", count);
    printf("\n");
    printf("===========================================================\n");

    return 0;
}