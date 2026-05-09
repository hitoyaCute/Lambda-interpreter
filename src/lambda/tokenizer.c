/************************************************************************/



#include "tokenizer.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define OR ||
#define AND &&

struct TOKEN {
    char* value;
    TOKEN_TYPE type;
};

struct TOKENS {
    Token* tokens;
    uint32_t count;
    uint32_t capacity;
};

Tokens TOKENS_INIT() {
    Tokens tok = {0};
    tok.capacity = 1;
    tok.tokens = malloc(sizeof(Tokens));

    return tok;
}

void TOKEN_PUSHBACK(Token tok, Tokens* tok_pool) {
    if (tok_pool->count >= tok_pool->capacity) {
        // allocate
        tok_pool->capacity *= 2;
        tok_pool->tokens = realloc(tok_pool->tokens,tok_pool->capacity * sizeof(Token));
        // check if the allocation was successful
        if (tok_pool->tokens == NULL) {
            fprintf(stderr, "unable to allocate token pool\n");
            exit(1);
        }
    }
    tok_pool->tokens[tok_pool->count++] = tok;
}

// helper constructor for '('
void APPEND_TOK_LPAREN(Tokens* tok_pool) {
    Token tok = {0};
    tok.type = TOKEN_LPAREN;
    TOKEN_PUSHBACK(tok, tok_pool);
}

// helper constructor for ')'
void APPEND_TOK_RPAREN(Tokens* tok_pool) {
    Token tok = {0};
    tok.type = TOKEN_RPAREN;
    TOKEN_PUSHBACK(tok, tok_pool);
}

// helper constructor for '.'
void APPEND_TOK_DOT(Tokens* tok_pool) {
    Token tok = {0};
    tok.type = TOKEN_DOT;
    TOKEN_PUSHBACK(tok, tok_pool);
}

// helper constructor for '\'
void APPEND_TOK_LAMBDA(Tokens* tok_pool) {
    Token tok = {0};
    tok.type = TOKEN_LAMBDA;
    TOKEN_PUSHBACK(tok, tok_pool);
}

// helper constructor for identifiers which is seperated by space or other tokens
void APPEND_TOK_IDENT(const char* value, Tokens* tok_pool) {
    Token tok = {0};
    tok.type = TOKEN_IDENT;
    tok.value = strdup(value);
    TOKEN_PUSHBACK(tok, tok_pool);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
[[nodiscard]] Tokens* Tokenize(const char *input, const size_t len) {
    Tokens* tokens = malloc(sizeof(Tokens));
    *tokens = TOKENS_INIT();
    
    for (int i = 0; i < len; i++) {
        
        switch (input[i]) {
            case '\\':
                APPEND_TOK_LAMBDA(tokens);
                break;
            case '(':
                APPEND_TOK_LPAREN(tokens);
                break;
            case ')':
                APPEND_TOK_RPAREN(tokens);
                break;
            case '.':
                APPEND_TOK_DOT(tokens);
                break;
            default:break;
        }
    }

    return tokens;
}


