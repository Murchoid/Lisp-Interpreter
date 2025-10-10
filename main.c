#include <stdlib.h>
#include <stdio.h>
#include "gc.h"
#include "object.h"
#include "parser.h" 


// ---------- GC TEST ----------
void test_gc() {
    VM* vm = newVM();

    Object* a = newNumber(vm, 10);
    Object* b = newSymbol(vm, "hello");
    Object* pair = newPair(vm, a, b);

    push(vm, pair);

    printf("Before GC:\n");
    printObject(pair);
    printf("\n");

    gc_collect(vm);

    printf("After GC:\n");
    printObject(pair);
    printf("\n");

    pop(vm);
    gc_collect(vm);

    printf("After popping roots:\n");
    printObject(pair);

    free(vm);
}


// ---------- PARSER TEST ----------
const char* tokenTypeName(TokenType type) {
    switch (type) {
        case TOKEN_EOF:     return "EOF";
        case TOKEN_LPAREN:  return "LPAREN";
        case TOKEN_RPAREN:  return "RPAREN";
        case TOKEN_QUOTE:   return "QUOTE";
        case TOKEN_NUMBER:  return "NUMBER";
        case TOKEN_SYMBOL:  return "SYMBOL";
        case TOKEN_ERROR:   return "ERROR";
        default:            return "UNKNOWN";
    }
}

void test_parser() {
    const char* source = "(+ 123 (* 4 5))";
    Parser parser = { source, 0 };

    printf("\n\n--- PARSER TEST ---\n");
    printf("Input: %s\n\n", source);
    printf("Tokens:\n");

    while (1) {
        Token token = nextToken(&parser);

        printf("%-8s | Text: '", tokenTypeName(token.type));
        for (int i = 0; i < token.length; i++) {
            putchar(token.start[i]);
        }
        printf("'\n");

        if (token.type == TOKEN_EOF || token.type == TOKEN_ERROR)
            break;
    }
}


// ---------- MAIN ----------
int main(void) {
    printf("--- GC TEST ---\n");
    test_gc();

    test_parser(); 

    return 0;
}
