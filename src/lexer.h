/*
* Name: Akshay Mittha
* Registration No.: 25048_081
* Date: 18 / 06 / 2026 
* Description: Header file containing the blueprints for the Lexical Analyzer.
             Defines constants, token types, data structures (Token, Lexer), 
             and declares function prototypes.
*/

/*
 * ============================================================
 *  lexer.h  —  Blueprint for the Lexical Analyzer
 * ============================================================
 *  This header file declares:
 *    1. Constants
 *    2. Token types  (what kind of thing did we find?)
 *    3. Data structs (how do we store a token & the lexer state?)
 *    4. Function prototypes (what can other files call?)
 *
 *  Rule: NEVER put function bodies here. Only declarations.
 * ============================================================
*/

#ifndef LEXER_H     // * Include guard — prevents double-including
#define LEXER_H     // * this file if multiple .c files use it 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
   ─────────────────────────────────────────────
   1.  CONSTANTS
   ─────────────────────────────────────────────
*/
#define TOKEN_MAX_LEN   100     // * Max characters a single token can hold 
#define MAX_KEYWORDS    32      // * How many keywords our language supports

/*
   ─────────────────────────────────────────────
   2.  TOKEN TYPES  (the enum)
   ─────────────────────────────────────────────
   An enum gives a readable name to each integer.
   TOKEN_KEYWORD = 0, TOKEN_IDENTIFIER = 1, etc.
   ───────────────────────────────────────────── 
*/
typedef enum _Token_Types
{
    TOKEN_KEYWORD,        // * int, float, if, else, while, return … 
    TOKEN_IDENTIFIER,     // * variable / function names: x, count, myFunc 
    TOKEN_NUMBER,         // * integer literals: 42, 0, 100             
    TOKEN_OPERATOR,       // * +  -  *  /  =  ==  !=  <  > <= >= += -= *= /= %= ^= &= |= && || ++ --            
    TOKEN_PUNCTUATION,    // * ;  ,  (  )  {  }                        
    TOKEN_STRING,         // * "hello world"                            
    TOKEN_UNKNOWN,        // * anything we don't recognize              
    TOKEN_EOF             // * end of input — signals the loop to stop  
}TokenType;

/* 
   ─────────────────────────────────────────────
   3.  DATA STRUCTURES
   ───────────────────────────────────────────── 
*/
 
/*
    * Token  — one unit of meaning extracted from source code.

    * type  : what category this token belongs to (see enum above)
    * value : the actual text of the token, e.g. "int" or "42"
*/
typedef struct _Token_
{
    TokenType type;
    char value[TOKEN_MAX_LEN];
}Token;


/*
    * Lexer  — the "cursor" that walks through the source code.
    
    * source : pointer to the full input string (source code)
    * pos    : current index into source[] we are reading
    * length : total number of characters in source

    * Think of this like a bookmark inside the source string.
*/
typedef struct
{
    char *source;  
    int pos;        
    int length;     
}Lexer;

/* --- Setup --- */

/*
    * init_lexer()
    * Fills in the Lexer struct so we are ready to start scanning.
    * Must be called BEFORE get_next_token().
*/
void init_lexer(Lexer *lexer, char *source);

/* --- Core scanning --- */

/*
    * get_next_token()
    * Reads from the current position forward and returns
    * the next complete Token.  Advances lexer->pos automatically.
    * Returns TOKEN_EOF when there is nothing left to read.
*/
Token get_next_token(Lexer *lexer);

/* --- Helpers (used internally by get_next_token) --- */

/*
    * skip_whitespace()
    * Moves lexer->pos past spaces, tabs, and newlines.
*/
void skip_whitespaces(Lexer *lexer);

/*
    * is_keyword()
    * Returns 1 if the given word is a language keyword, 0 otherwise.
    * Example: is_keyword("int") → 1,  is_keyword("foo") → 0
*/
int is_keyword(char *word);

/* --- Output / display --- */

/*
    * print_token()
    * Prints a single token in a readable format, e.g.:
    * [KEYWORD]     int
    * [IDENTIFIER]  x
*/
void print_token(Token token);

/*
    * token_type_to_string()
    * Converts a TokenType enum value to its name as a string.
    * Example: token_type_to_string(TOKEN_NUMBER) → "NUMBER"
*/
char *token_type_to_string(TokenType type);

#endif // * LEXER_H