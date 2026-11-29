#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

static const char *keywords[MAX_KEYWORDS] =
{
    "int", "float", "return", "if", "else",
    "while", "for", "do", "break", "continue",
    "char", "double", "void", "switch", "case",
    "default", "const", "static", "sizeof", "struct"
};

static const char *operators = "+-*/%=!<>|&";
static const char *specialCharacters = ",;{}()[]";

static FILE *fp;

/* ==================== Helper Functions ==================== */

// Check whether the given string is a keyword
int isKeyword(const char *str)
{
    for (int i = 0; i < MAX_KEYWORDS; i++)
    {
        if (strcmp(str, keywords[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

// Check whether the given string is a valid identifier
int isIdentifier(const char *str)
{
    int i = 0;

    // First character must be alphabet or underscore
    if (!(isalpha(str[0]) || str[0] == '_'))
    {
        return 0;
    }

    // Remaining characters can be alphabet, digit or underscore
    for (i = 1; str[i] != '\0'; i++)
    {
        if (!(isalnum(str[i]) || str[i] == '_'))
        {
            return 0;
        }
    }

    return 1;
}

// Check whether the given string is a numeric constant
int isConstant(const char *str)
{
    int i = 0;
    int dot = 0;

    if (str[0] == '\0')
    {
        return 0;
    }

    while (str[i] != '\0')
    {
        if (str[i] == '.')
        {
            // Allow only one decimal point
            if (dot == 1)
            {
                return 0;
            }

            dot = 1;
        }
        else if (!isdigit(str[i]))
        {
            return 0;
        }

        i++;
    }

    return 1;
}

// Check whether the character is a special character
int isSpecialCharacter(char ch)
{
    if (strchr(specialCharacters, ch) != NULL)
    {
        return 1;
    }

    return 0;
}

// Check whether the character is an operator
int isOperator(const char *str)
{
    if (strchr(operators, str[0]) != NULL)
    {
        return 1;
    }

    return 0;
}

/* ==================== Lexer Initialization ==================== */

// Open the source file
int initializeLexer(const char *filename)
{
    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Error: Unable to open file\n");
        return 0;
    }
    return 1;
}

/* ==================== Get Next Token ==================== */

// Read and return the next token from the source file
Token getNextToken()
{
    Token token;
    int ch;

    ch = fgetc(fp);

    // Check for end of file
    if (ch == EOF)
    {
        token.lexeme[0] = '\0';
        token.type = UNKNOWN;
        return token;
    }

    // Skip whitespace
    while (isspace(ch))
    {
        ch = fgetc(fp);

        if (ch == EOF)
        {
            token.lexeme[0] = '\0';
            token.type = UNKNOWN;
            return token;
        }
    }

    /* ==================== Identifier / Keyword ==================== */

    if (isalpha(ch) || ch == '_')
    {
        int i = 0;

        // Read the complete identifier or keyword
        while (isalnum(ch) || ch == '_')
        {
            token.lexeme[i++] = ch;
            ch = fgetc(fp);
        }

        token.lexeme[i] = '\0';

        // Check whether the token is a keyword
        if (isKeyword(token.lexeme))
        {
            token.type = KEYWORD;
        }
        // Otherwise check whether it is an identifier
        else if (isIdentifier(token.lexeme))
        {
            token.type = IDENTIFIER;
        }
        else
        {
            token.type = UNKNOWN;
        }

        // Put back the character belonging to the next token
        if (ch != EOF)
        {
            ungetc(ch, fp);
        }

        return token;
    }

    /* ==================== Special Character ==================== */

    if (isSpecialCharacter(ch))
    {
        token.lexeme[0] = ch;
        token.lexeme[1] = '\0';
        token.type = SPECIAL_CHARACTER;

        return token;
    }

    /* ==================== Character Constant ==================== */

    if (ch == '\'')
    {
        int i = 0;

        // Store opening single quote
        token.lexeme[i++] = ch;

        // Read character inside single quotes
        ch = fgetc(fp);

        if (ch != EOF)
        {
            token.lexeme[i++] = ch;
        }

        // Read closing single quote
        ch = fgetc(fp);

        if (ch == '\'')
        {
            token.lexeme[i++] = ch;
            token.lexeme[i] = '\0';

            token.type = CONSTANT;

            return token;
        }
    }

    /* ==================== String Constant ==================== */

    if (ch == '"')
    {
        int i = 0;

        // Store opening double quote
        token.lexeme[i++] = ch;

        ch = fgetc(fp);

        // Read string until closing double quote
        while (ch != '"' && ch != EOF)
        {
            token.lexeme[i++] = ch;

            // Handle escape sequence
            if (ch == '\\')
            {
                ch = fgetc(fp);

                if (ch != EOF)
                {
                    token.lexeme[i++] = ch;
                }
            }

            ch = fgetc(fp);
        }

        // Store closing double quote
        if (ch == '"')
        {
            token.lexeme[i++] = ch;
            token.lexeme[i] = '\0';

            token.type = CONSTANT;

            return token;
        }
    }

    /* ==================== Numeric Constant ==================== */

    if (isdigit(ch))
    {
        int i = 0;
        int dot = 0;

        // Read integer or decimal constant
        while (isdigit(ch) || (ch == '.' && dot == 0))
        {
            if (ch == '.')
            {
                dot = 1;
            }

            token.lexeme[i++] = ch;
            ch = fgetc(fp);
        }

        token.lexeme[i] = '\0';

        // Check whether the number is a valid constant
        if (isConstant(token.lexeme))
        {
            token.type = CONSTANT;
        }
        else
        {
            token.type = UNKNOWN;
        }

        // Put back the character belonging to the next token
        if (ch != EOF)
        {
            ungetc(ch, fp);
        }

        return token;
    }

    /* ==================== Comments / Operators ==================== */

    if (ch == '/')
    {
        int next = fgetc(fp);

        // Handle single-line comment
        if (next == '/')
        {
            // Skip characters until newline or end of file
            while ((ch = fgetc(fp)) != '\n' && ch != EOF)
            {
            }

            // Get the next actual token
            return getNextToken();
        }

        // Handle multi-line comment
        else if (next == '*')
        {
            ch = fgetc(fp);

            while (ch != EOF)
            {
                if (ch == '*')
                {
                    ch = fgetc(fp);

                    // Check for closing comment
                    if (ch == '/')
                    {
                        return getNextToken();
                    }
                }
                else
                {
                    ch = fgetc(fp);
                }
            }

            // Comment was not closed
            token.lexeme[0] = '\0';
            token.type = UNKNOWN;

            return token;
        }

        // Handle normal division operator
        else
        {
            if (next != EOF)
            {
                ungetc(next, fp);
            }
        }
    }

    /* ==================== Preprocessor ==================== */

    if (ch == '#')
    {
        // Skip the complete preprocessor line
        while ((ch = fgetc(fp)) != '\n' && ch != EOF)
        {
        }

        return getNextToken();
    }

    /* ==================== Operator ==================== */

    token.lexeme[0] = ch;
    token.lexeme[1] = '\0';

    if (isOperator((char[]){ch, '\0'}))
    {
        int next = fgetc(fp);

        // Check for two-character operators
        if (next == '=' ||
            (ch == '&' && next == '&') ||
            (ch == '|' && next == '|'))
        {
            token.lexeme[0] = ch;
            token.lexeme[1] = next;
            token.lexeme[2] = '\0';
        }
        else
        {
            // Single-character operator
            token.lexeme[0] = ch;
            token.lexeme[1] = '\0';

            // Put back the next character
            if (next != EOF)
            {
                ungetc(next, fp);
            }
        }

        token.type = OPERATOR;

        return token;
    }

    /* ==================== Unknown Token ==================== */

    token.lexeme[0] = ch;
    token.lexeme[1] = '\0';
    token.type = UNKNOWN;

    return token;
}
