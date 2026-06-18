/*
* Name: Akshay Mittha
* Registration No.: 25048_081
* Date: 18 / 06 / 2026
* Description: Main entry point for the Command Line Lexical Analyzer.
             Reads the source code from a file and prints the generated tokens in a formatted table.
*/
#include "lexer.h"

/*
* Name: main
* Input: argc (argument count), argv (argument vector containing the filename)
* Output: int (0 on success, 1 on failure)
* Description: Validates command-line arguments, reads the specified file into memory,
             initializes the lexer, and iteratively extracts and prints tokens until EOF.
*/
int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        fprintf(stderr, "Usage: ./a.out <filename>\n");
        return 1;
    }

    char *filename = argv[1];

    FILE *fp = fopen(filename, "r");
    if(fp == NULL)
    {
        perror("ERROR: ");
        return 1;
    }
    fseek(fp, 0l, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    char *str = (char *) malloc(size + 1);
    if(str == NULL)
    {
        perror("ERROR : ");
        return 1;
    }
    fread(str, sizeof(char), size, fp);
    str[size] = '\0';
    fclose(fp);

    printf("\n");
    printf("  ╔═════════════════════════════════════════════════╗\n");
    printf("  ║           🔍 LEXICAL ANALYZER 🔍                ║\n");
    printf("  ╠═════════════════════════════════════════════════╣\n");
    printf("  ║   File : %-38.38s ║\n", filename);
    printf("  ╚═════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("  ┌──────────────────────┬──────────────────────────┐\n");
    printf("  │      TOKEN TYPE      │       TOKEN VALUE        │\n");
    printf("  ├──────────────────────┼──────────────────────────┤\n");

    // * Initializing Lexer
    Lexer lexer;
    init_lexer(&lexer, str);

    Token t;
    int token_count = 0;
    do
    {
        t = get_next_token(&lexer);
        print_token(t);
        token_count++;
    } while (t.type != TOKEN_EOF);

    printf("  └──────────────────────┴──────────────────────────┘\n");
    printf("\n");
    printf("  ╔═════════════════════════════════════════════════╗\n");
    printf("  ║   Tokens Generated : %-26d ║\n", token_count);
    printf("  ╚═════════════════════════════════════════════════╝\n");
    printf("\n");

    free(str);
    return 0;
}