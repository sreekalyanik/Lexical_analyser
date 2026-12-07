
#ifndef LEXER_H
#define LEXER_H

/* Maximum number of keywords */
#define MAX_KEYWORDS 20

/* Maximum size of a token */
#define MAX_TOKEN_SIZE 100

/* Enumeration for different token types */
typedef enum
{
    KEYWORD,
    OPERATOR,
    SPECIAL_CHARACTER,
    CONSTANT,
    IDENTIFIER,
    STRING_LITERAL,
    ARRAY,
    UNKNOWN,
    END_OF_FILE
} TokenType;

/* Structure to store token information */
typedef struct
{
    char lexeme[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

/* Function declarations */

/* Open the input C file */
void initializeLexer(const char *filename);

/* Get the next token from the input file */
Token getNextToken(void);

/* Categorize the extracted token */
void categorizeToken(Token *token);

/* Close the input file */
void closeLexer(void);

/* Check whether the input file opened successfully */
int isLexerFileOpen(void);

/* Check whether the given string is a keyword */
int isKeyword(const char *str);

/* Check whether the given string is an operator */
int isOperator(const char *str);

/* Check whether the character is a special character */
int isSpecialCharacter(char ch);

/* Check whether the given string is a constant */
int isConstant(const char *str);

/* Check whether the given string is an identifier */
int isIdentifier(const char *str);

#endif
