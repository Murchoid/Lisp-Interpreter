#include <stddef.h>
#include "parser.h"

void initParser(Parser* parser, VM* vm, const char* source) {

}

Token nextToken(Parser* parser) {
    Token currentToken = {TOKEN_ERROR, NULL,0};
    if(parser == NULL) {
        return currentToken;
    }

    int token = parser->position;
    while(parser->input[token] == ' ' || parser->input[token] == '\t' || parser->input[token] == '\n') {
        parser->position++;
        token++;
    }
    token = parser->position;
    

    switch(parser->input[token]) {
        case '\0': 
        {
            currentToken.type = TOKEN_EOF;
            currentToken.start = parser->input + parser->position;
            currentToken.length = 1;
            return currentToken;
        }
        case '(':
        {
            currentToken.type = TOKEN_LPAREN;
            currentToken.start = parser->input + parser->position;
            currentToken.length = 1;
            parser->position++;
            return currentToken;
        }
        case ')':
        {
            currentToken.type = TOKEN_RPAREN;
            currentToken.start = parser->input + parser->position;
            currentToken.length = 1;
            parser->position++;
            return currentToken;
        }
        case '\'':
        {
            currentToken.type = TOKEN_QUOTE;
            currentToken.start = parser->input + parser->position;
            currentToken.length = 1;
            parser->position++;
            return currentToken;
        }
        case '0': 
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        {
            currentToken.type = TOKEN_NUMBER;
            currentToken.start = parser->input + parser->position;
            while(parser->input[token] >= '0' && parser->input[token] <= '9'){
                token++;
            }
            parser->position = token;
            currentToken.length = parser->input + parser->position - currentToken.start;
            return currentToken;
        }
        case '*':
        case '-':
        case '<':
        case '>': 
        case '=':
        case '+':
        {
            currentToken.type = TOKEN_SYMBOL;
            currentToken.start = parser->input + token;
            while (parser->input[token] != '\0' &&
                   parser->input[token] != '(' &&
                   parser->input[token] != ')' &&
                   parser->input[token] != ' ' &&
                   parser->input[token] != '\t' &&
                   parser->input[token] != '\n')
            {
                token++;
            }

            parser->position = token;
            currentToken.length = parser->input + parser->position - currentToken.start;
            return currentToken;
        }
        default:
        {
            currentToken.type = TOKEN_ERROR;
            currentToken.start= parser->input + token;
            currentToken.length = 1;
            return currentToken;
        }
    }

}

Object* readExpr(Parser* parser) {

}

Object* readList(Parser* parser) {

}

Object* parse(Parser* parser) {

}