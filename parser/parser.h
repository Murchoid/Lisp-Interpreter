#ifndef PARSER_H
#define PARSER_H

#include "object.h"
#include "gc.h"

// Represents a token type during lexing
typedef enum {
    TOKEN_LPAREN,   // (
    TOKEN_RPAREN,   // )
    TOKEN_NUMBER,   // e.g. 123
    TOKEN_SYMBOL,   // e.g. cons, x, +, foo
    TOKEN_QUOTE,    // '
    TOKEN_EOF,
    TOKEN_ERROR
} TokenType;

typedef struct {
    TokenType type;
    const char* start;   // Pointer to start of token in source
    int length;          // Token length
} Token;

// The parser (reader) state
typedef struct {
    const char* input;   // Full input string
    int position;        // Current index
    Token current;       // Current token
    VM* vm;              // For allocating new objects
} Parser;

// Initialize a parser with VM and source string
void initParser(Parser* parser, VM* vm, const char* source);

// Get the next token (lexer step)
Token nextToken(Parser* parser);

// Read a Lisp expression (the core entry point)
// This is the equivalent of Lisp's "read()" function
Object* readExpr(Parser* parser);

// Read a list (helper for when '(' is encountered)
Object* readList(Parser* parser);

// Parse the entire input string into a Lisp Object tree
Object* parse(Parser* parser);

#endif
