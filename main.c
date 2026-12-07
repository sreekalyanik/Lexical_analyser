
#include <stdio.h>
#include "lexer.h"

int main(int argc, char *argv[])
{
    Token token;

    /* Check whether the filename is provided */
    if (argc != 2)
    {
        printf("Usage: ./lexical_analyser <.c file>\n");
        return 1;
    }

    /* Open the input C file */
    initializeLexer(argv[1]);

    /* Check whether the file opened successfully */
    if (!isLexerFileOpen())
    {
        printf("Open : %s : Failure\n", argv[1]);
        return 1;
    }

    printf("Open : %s : Success\n", argv[1]);

    /* Display parsing start message */
    printf("Parsing : %s : Started\n\n", argv[1]);

    /* Extract and display tokens until end of file */
    while (1)
    {
        token = getNextToken();

        /* Stop when the end of file is reached */
        if (token.type == END_OF_FILE)
            break;

        /* Display the token according to its category */
        switch (token.type)
        {
            case KEYWORD:
                printf("Keyword     : %s\n", token.lexeme);
                break;

            case IDENTIFIER:
                printf("Identifier  : %s\n", token.lexeme);
                break;

            case ARRAY:
                printf("Array       : %s\n", token.lexeme);
                break;

            case OPERATOR:
            case SPECIAL_CHARACTER:
                printf("Operator    : %s\n", token.lexeme);
                break;

            case CONSTANT:
            case STRING_LITERAL:
                printf("Literal     : %s\n", token.lexeme);
                break;

            case UNKNOWN:
                printf("Unknown     : %s\n", token.lexeme);
                break;

            default:
                break;
        }
    }

    /* Display parsing completion message */
    printf("\nParsing : %s : Done\n", argv[1]);

    /* Close the input file */
    closeLexer();

    return 0;
}
