
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

/* File pointer to access the input C file */
static FILE *fp;

/* List of supported C keywords */
static const char *keywords[MAX_KEYWORDS] =
{
    "int", "float", "return", "if", "else",
    "while", "for", "do", "break", "continue",
    "char", "double", "void", "switch", "case",
    "default", "const", "static", "sizeof", "struct"
};

/* List of supported operators */
static const char *operators[] =
{
    "+", "-", "*", "/", "%", "=", "==", "!=",
    "<", ">", "<=", ">=", "++", "--", "+=", "-=",
    "*=", "/=", "&&", "||", "!", "&", "|", "^",
    "~", "<<", ">>", "->", NULL
};

/* List of special characters */
static const char *specialCharacters = ",;{}()[]";

/* Open the input file in read mode */
void initializeLexer(const char *filename)
{
    fp = fopen(filename, "r");
}

/* Check whether the input file is opened */
int isLexerFileOpen(void)
{
    return fp != NULL;
}

/* Close the input file */
void closeLexer(void)
{
    if (fp != NULL)
    {
        fclose(fp);
        fp = NULL;
    }
}

/* Check whether the given string is a keyword */
int isKeyword(const char *str)
{
    int i;

    for (i = 0; i < MAX_KEYWORDS; i++)
    {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }

    return 0;
}

/* Check whether the given string is an operator */
int isOperator(const char *str)
{
    int i = 0;

    while (operators[i] != NULL)
    {
        if (strcmp(str, operators[i]) == 0)
            return 1;

        i++;
    }

    return 0;
}

/* Check whether the character is a special character */
int isSpecialCharacter(char ch)
{
    return strchr(specialCharacters, ch) != NULL;
}

/* Check whether the string represents an integer or decimal constant */
int isConstant(const char *str)
{
    int i = 0;
    int dot = 0;
    int digit = 0;

    if (str[i] == '\0')
        return 0;

    while (str[i] != '\0')
    {
        if (isdigit((unsigned char)str[i]))
        {
            digit = 1;
        }
        else if (str[i] == '.' && dot == 0)
        {
            dot = 1;
        }
        else
        {
            return 0;
        }

        i++;
    }

    return digit;
}

/* Check whether the string is a valid identifier */
int isIdentifier(const char *str)
{
    int i;

    /* Identifier must start with alphabet or underscore */
    if (!isalpha((unsigned char)str[0]) && str[0] != '_')
        return 0;

    /* Remaining characters can be alphabets, digits or underscores */
    for (i = 1; str[i] != '\0'; i++)
    {
        if (!isalnum((unsigned char)str[i]) && str[i] != '_')
            return 0;
    }

    return 1;
}

/* Categorize the extracted token */
void categorizeToken(Token *token)
{
    if (isKeyword(token->lexeme))
        token->type = KEYWORD;

    else if (isConstant(token->lexeme))
        token->type = CONSTANT;

    else if (isIdentifier(token->lexeme))
        token->type = IDENTIFIER;

    else
        token->type = UNKNOWN;
}

/* Extract the next token from the input file */
Token getNextToken(void)
{
    Token token;
    int ch;
    int next;

    token.lexeme[0] = '\0';
    token.type = UNKNOWN;

    /* Check whether the file is available */
    if (fp == NULL)
    {
        token.type = END_OF_FILE;
        return token;
    }

    ch = fgetc(fp);

    /* Skip whitespace and comments */
    while (ch != EOF)
    {
        /* Ignore spaces, tabs and newlines */
        if (isspace((unsigned char)ch))
        {
            ch = fgetc(fp);
            continue;
        }

        /* Check for comments */
        if (ch == '/')
        {
            next = fgetc(fp);

            /* Skip single-line comments */
            if (next == '/')
            {
                while ((ch = fgetc(fp)) != EOF && ch != '\n');

                ch = fgetc(fp);
                continue;
            }

            /* Skip multi-line comments */
            if (next == '*')
            {
                int previous = 0;

                while ((ch = fgetc(fp)) != EOF)
                {
                    if (previous == '*' && ch == '/')
                        break;

                    previous = ch;
                }

                ch = fgetc(fp);
                continue;
            }

            /* Return the extra character to the stream */
            if (next != EOF)
                ungetc(next, fp);
        }

        break;
    }

    /* Check for end of file */
    if (ch == EOF)
    {
        token.type = END_OF_FILE;
        return token;
    }

    /* Skip preprocessor directives such as #include */
    if (ch == '#')
    {
        while ((ch = fgetc(fp)) != EOF && ch != '\n');

        return getNextToken();
    }

    /* Identify string literals */
    if (ch == '"')
    {
        int i = 0;

        token.lexeme[i++] = ch;

        while ((ch = fgetc(fp)) != EOF && ch != '"')
        {
            /* Handle escape sequences */
            if (ch == '\\')
            {
                if (i < MAX_TOKEN_SIZE - 1)
                    token.lexeme[i++] = ch;

                ch = fgetc(fp);
            }

            if (ch == EOF)
                break;

            if (i < MAX_TOKEN_SIZE - 1)
                token.lexeme[i++] = ch;
        }

        /* Store the closing double quote */
        if (ch == '"' && i < MAX_TOKEN_SIZE - 1)
            token.lexeme[i++] = '"';

        token.lexeme[i] = '\0';
        token.type = STRING_LITERAL;

        return token;
    }

    /* Identify character constants */
    if (ch == '\'')
    {
        int i = 0;

        token.lexeme[i++] = ch;

        while ((ch = fgetc(fp)) != EOF && ch != '\'')
        {
            /* Handle escape sequences */
            if (ch == '\\')
            {
                if (i < MAX_TOKEN_SIZE - 1)
                    token.lexeme[i++] = ch;

                ch = fgetc(fp);
            }

            if (ch == EOF)
                break;

            if (i < MAX_TOKEN_SIZE - 1)
                token.lexeme[i++] = ch;
        }

        /* Store the closing single quote */
        if (ch == '\'' && i < MAX_TOKEN_SIZE - 1)
            token.lexeme[i++] = '\'';

        token.lexeme[i] = '\0';
        token.type = CONSTANT;

        return token;
    }

    /* Identify identifiers, keywords and numbers */
    if (isalnum((unsigned char)ch) || ch == '_')
    {
        int i = 0;
        int is_number = isdigit((unsigned char)ch);
        long position;

        /* Collect characters belonging to the token */
        while (isalnum((unsigned char)ch) || ch == '_' ||
               (is_number && ch == '.'))
        {
            if (i < MAX_TOKEN_SIZE - 1)
                token.lexeme[i++] = ch;

            ch = fgetc(fp);
        }

        token.lexeme[i] = '\0';

        /* Return the extra character to the input stream */
        if (ch != EOF)
            ungetc(ch, fp);

        /* Categorize the extracted token */
        categorizeToken(&token);

        /* Check whether the identifier represents an array */
        if (token.type == IDENTIFIER)
        {
            position = ftell(fp);

            ch = fgetc(fp);

            /* Ignore whitespace before the opening bracket */
            while (ch != EOF && isspace((unsigned char)ch))
                ch = fgetc(fp);

            if (ch == '[')
                token.type = ARRAY;

            /* Restore the original file position */
            fseek(fp, position, SEEK_SET);
        }

        return token;
    }

    /* Identify operators */
    if (strchr("+-*/%=!<>&|^~", ch) != NULL)
    {
        int i = 0;

        token.lexeme[i++] = ch;
        token.lexeme[i] = '\0';

        /* Check whether the operator has two characters */
        next = fgetc(fp);

        if (next != EOF)
        {
            char temp[3];

            temp[0] = ch;
            temp[1] = next;
            temp[2] = '\0';

            if (isOperator(temp))
            {
                token.lexeme[i++] = next;
                token.lexeme[i] = '\0';
            }
            else
            {
                ungetc(next, fp);
            }
        }

        if (isOperator(token.lexeme))
            token.type = OPERATOR;
        else
            token.type = UNKNOWN;

        return token;
    }

    /* Identify special characters */
    if (isSpecialCharacter(ch))
    {
        token.lexeme[0] = ch;
        token.lexeme[1] = '\0';
        token.type = SPECIAL_CHARACTER;

        return token;
    }

    /* Store any unrecognized character */
    token.lexeme[0] = ch;
    token.lexeme[1] = '\0';
    token.type = UNKNOWN;

    return token;
}
