// if INCLUDE_LAMBDA_TOKENIZE_H_ is not defines
#ifndef INCLUDE_LAMBDA_TOKENIZE_H_

// define INCLUDE_LAMBDA_TOKENIZE_H_ and set nothing to it
#define INCLUDE_LAMBDA_TOKENIZE_H_

// and define the header symbols

#include <stdbool.h>
#include <stddef.h>
#include "UTILS/UTILS.h"
typedef enum: unsigned char {
    TOKEN_LPAREN,  // (
    TOKEN_RPAREN,  // )
    TOKEN_DOT,     // .    for separating function arguments from the body in lambda expressions
    TOKEN_LAMBDA,  // '\'  for lambda abstraction aka function definition (anounymous function)
    TOKEN_EQUAL,   // =   for defining variables
    // TODO:
    // TOKEN_COMMENT, // -- for comments and multiline comments dont exist yet, this exist for future comment documentation
    // TOKEN_PRINT,   // literal 'print' for displaying function values and should recognize church numerals for printing as well
    TOKEN_IDENT,   // identifiers (e.g., variable names, function arguments)
    /* Lists of all the valid itendifers
     * - a-z
     *   A-Z
     *   0-9
     *   extra special characters if needed
     *   _ (underscore)
     *   //
     *   &
     *   *
     *   +
     *   -
     *   /
     *   !
     *   @
     *   #
     *   $
     *   %
     *   ^
     *   identifers combinations of the above characters on any order and any length
     * - identifiers are seperated by space or other tokens
     * */
    EOF = 0xFF // end of file/input
} TOKEN_TYPE;

// forward declare the structs

// Token type
typedef struct TOKEN Token;
// token pool type
typedef struct TOKENS Tokens;

// token checker for valid identifier characters
bool is_valid_ident_char(char c) {
    return (c >= 'a' AND c <= 'z') OR (c >= 'A' AND c <= 'Z') OR (c >= '0' AND c <= '9') OR c == '_' ;
}

//////////////////////////////////////////////////////////////////////////
/// \brief process the input string and return a list of tokens
///
/// \param input the input string to tokenize
///
/// \return a list of tokens representing the input string
//////////////////////////////////////////////////////////////////////////
[[nodiscard]] Tokens* Tokenize(const char* input, const size_t len);

#endif  // INCLUDE_LAMBDA_TOKENIZE_H_
