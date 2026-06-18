/*
* Name: Akshay Mittha
* Registration No.: 25048_081
* Date: 18 / 06 / 2026
* Description: Implementation of the Lexical Analyzer core functions. 
             Contains logic to scan characters, group them into tokens, and identify their types.
*/

#include "lexer.h"

/*
* Name: init_lexer
* Input: Lexer *lexer, char *source
* Output: void
* Description: Initializes the lexer state with the source string, setting the starting position to 0 and calculating the length.
*/
void init_lexer(Lexer *lexer, char *source)
{
    lexer -> source = source;
    lexer -> pos = 0;
    lexer -> length = strlen(source);
}

/*
* Name: token_type_to_string
* Input: TokenType type
* Output: char * (String representation)
* Description: Converts a TokenType enum value into its corresponding string name for printing purposes.
*/
char *token_type_to_string(TokenType type)
{
    switch(type)
    {
        case TOKEN_KEYWORD: return "KEYWORD";
        case TOKEN_IDENTIFIER: return "IDENTIFIER";
        case TOKEN_NUMBER: return "NUMBER";
        case TOKEN_OPERATOR: return "OPERATOR";
        case TOKEN_PUNCTUATION: return "PUNCTUATION";
        case TOKEN_STRING: return "STRING";
        case TOKEN_EOF: return "EOF";
        default: return "UNKNOWN";  
    }
}

/*
* Name: print_token
* Input: Token token
* Output: void
* Description: Prints a single token's type and value in a formatted table row for the UI.
*/
void print_token(Token token)
{
    printf("  │ %-20s │ %-24.24s │\n", token_type_to_string(token.type), token.value);
    return;
}

/*
* Name: skip_whitespaces
* Input: Lexer *lexer
* Output: void
* Description: Advances the lexer's position past any whitespace characters (spaces, tabs, newlines, carriage returns).
*/
void skip_whitespaces(Lexer *lexer)
{
    char ch;
    while(lexer -> pos < lexer->length)
    {
        ch = lexer -> source[lexer -> pos];
        if(ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r')
            lexer -> pos++;
        else
            break;
    }
    return;
}

/*
* Name: is_keyword
* Input: char *word
* Output: int (1 if keyword, 0 otherwise)
* Description: Checks if the provided string matches any predefined standard C language keywords.
*/
int is_keyword(char *word)
{
    char *keywords[MAX_KEYWORDS] = {"char", "int", "float", "double", "signed", "unsigned", "short", "long", "const", "volatile",
                                    "for" ,"while", "do", "goto", "break", "continue", "if", "else", "switch", "case", "default",
                                    "auto", "register", "static", "extern", "struct", "union", "enum", "typedef","void", "return", "sizeof"};
    for(int i = 0; i < MAX_KEYWORDS; i++)
    {
        if((strcmp(word, keywords[i])) == 0)
            return 1;
    }
    return 0;
}

/*
* Name: get_next_token
* Input: Lexer *lexer
* Output: Token
* Description: Scans the source code from the current position to extract and return the next valid token.
             Identifies numbers, keywords, identifiers, operators, punctuation, and strings.
*/
Token get_next_token(Lexer *lexer)
{
    Token token;
    
    token.value[0] = '\0';  // * Setting the token value to NULL character to avoid reading garbage value
    
    skip_whitespaces(lexer);    // * Skipping the white space

    if(lexer -> pos >= lexer -> length)
    {
        token.type = TOKEN_EOF;
        strcpy(token.value, "EOF");
        return token;
    }
    
    int i = 0;  // * Initial value 0
    char ch = lexer -> source[lexer -> pos]; // * First characker of the String
    
    // * Check if the String is a number 
    if(ch >= '0' && ch <= '9')
    {
        while(lexer -> pos < lexer -> length && lexer -> source[lexer -> pos] >= '0' && lexer -> source[lexer -> pos] <= '9')
        {
            token.value[i] = lexer -> source[lexer -> pos];
            i++;
            lexer -> pos += 1;
        }
        token.value[i] = '\0';
        token.type = TOKEN_NUMBER;
        return token;
    }

    // * Check if the string is a keyword or identifier
    else if((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_')
    {
        while(lexer -> pos < lexer -> length 
                && ((lexer -> source [lexer -> pos] >= 'A' && lexer -> source [lexer -> pos] <= 'Z') 
                || (lexer -> source [lexer -> pos] >= 'a' && lexer -> source [lexer -> pos] <= 'z') 
                || (lexer -> source [lexer -> pos] >= '0' && lexer -> source [lexer -> pos] <= '9')
                || lexer -> source [lexer -> pos] == '_'))
        {
            token.value[i] = lexer -> source [lexer -> pos];
            i++;
            (lexer -> pos) += 1;
        }
        token.value[i] = '\0';
        token.type = is_keyword(token.value) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
        return token;
    }

    // * Check if the string is an operator
    else if(ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' || ch == '<' || ch == '>' || ch == '='
            || ch == '!' || ch == '~' || ch == '&' || ch == '|' || ch == '^' || ch == '?')
    {
        token.value[i] = ch;
        i++;
        (lexer -> pos) += 1;
        if(lexer -> pos < lexer -> length)
        {
            ch = lexer -> source[lexer -> pos];
            if( (token.value[0] == '+' && ch == '+') || 
                (token.value[0] == '-' && ch == '-') ||
                (token.value[0] == '<' && ch == '<') ||
                (token.value[0] == '>' && ch == '>') ||
                (token.value[0] == '<' && ch == '=') ||
                (token.value[0] == '>' && ch == '=') ||
                (token.value[0] == '=' && ch == '=') ||
                (token.value[0] == '!' && ch == '=') ||
                (token.value[0] == '&' && ch == '&') ||
                (token.value[0] == '|' && ch == '|') ||
                (token.value[0] == '+' && ch == '=') ||
                (token.value[0] == '-' && ch == '=') ||
                (token.value[0] == '*' && ch == '=') ||
                (token.value[0] == '/' && ch == '=') ||
                (token.value[0] == '%' && ch == '=') ||
                (token.value[0] == '&' && ch == '=') ||
                (token.value[0] == '^' && ch == '=') ||
                (token.value[0] == '|' && ch == '='))
            {
                token.value[i] = ch;
                i++;
                (lexer -> pos) += 1;
            }
        }
        token.value[i] = '\0';
        token.type = TOKEN_OPERATOR;
        return token;
    }
    
    // * Check if the string is punctuation
    else if(ch == ';' || ch == ',' || ch == '(' || ch == ')' || ch == '{' || ch == '}')
    {
        token.value[0] = ch;
        token.value[1] = '\0';
        token.type = TOKEN_PUNCTUATION;
        (lexer -> pos) += 1;
        return token;
    }

    // * Check if the string is actual string
    else if(ch == '"')
    {
        (lexer -> pos) += 1;
        while(lexer -> pos < lexer -> length && lexer -> source[lexer -> pos] != '"')
        {
            token.value[i] = lexer -> source[lexer -> pos];
            i++;
            (lexer -> pos) += 1;
        }
        if(lexer -> pos < lexer -> length)
            (lexer -> pos) += 1;
        token.value[i] = '\0';
        token.type = TOKEN_STRING;
        return token;
    }

    // * Check if the string is unknown string
    else
    {
        token.value[0] = lexer -> source[lexer -> pos];
        token.value[1] = '\0';
        token.type = TOKEN_UNKNOWN;
        (lexer -> pos) += 1;
        return token;
    }
}