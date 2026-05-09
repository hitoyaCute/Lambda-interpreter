// if INCLUDE_LAMBDA_EXPR_H_ is not defined
#ifndef INCLUDE_LAMBDA_EXPR_H_
// define INCLUDE_LAMBDA_EXPR_H_ and doesnt set anythign to it
#define INCLUDE_LAMBDA_EXPR_H_

// then define the header symbols

typedef enum: char {
    // \func_arg. boby
    EXPR_FUN,
    // variable name
    EXPR_VAR,
    // (lhs rhs)
    EXPR_APP
} EXPR_TYPE;

// forward declare the structs

// expression struct
typedef struct EXPRESSION Expression;
// expressionpool struct
typedef struct ExpressionPool ExpressionPool;


//////////////////////////////////////////////////////////////////////////
/// \brief initializes an expression pool
/// 
/// \return a pointer to the newly created expression pool
//////////////////////////////////////////////////////////////////////////
[[nodiscard]] ExpressionPool* ExpressionPoolInit();

//////////////////////////////////////////////////////////////////////////
/// \brief adds an expression to the pool, resizing if necessary
///
/// \param expr the expression to add
/// \param pool the expression pool to add to
//////////////////////////////////////////////////////////////////////////
void ExpressionPool_pushback(Expression expr, ExpressionPool* pool);

//////////////////////////////////////////////////////////////////////////
/// \brief creates a variable expression
///
/// \param name the name of the variable, null terminated string
/// \param pool the expression pool to manage memory
///
/// \return a pointer to the newly created variable expression
//////////////////////////////////////////////////////////////////////////
[[maybe_unused]] Expression* VAR_EXPR(const char* name, ExpressionPool* pool);

//////////////////////////////////////////////////////////////////////////
/// \brief creates a function expression
///
/// \param arg the argument name of the function, null terminated string
/// \param body the body of the function expression
/// \param pool the expression pool to manage memory
///
/// \return a pointer to the newly created function expression
//////////////////////////////////////////////////////////////////////////
[[maybe_unused]] Expression* FUNC_EXPR(const char* arg, Expression *body, ExpressionPool* pool);

//////////////////////////////////////////////////////////////////////////
/// \brief creates an application expression
///
/// \param lhs the left-hand side expression (function)
/// \param rhs the right-hand side expression (argument)
/// \param pool the expression pool to manage memory
///
/// \return a pointer to the newly created application expression
//////////////////////////////////////////////////////////////////////////
[[maybe_unused]] Expression* APP_EXPR(Expression *lhs, Expression *rhs, ExpressionPool* pool);


//////////////////////////////////////////////////////////////////////////
/// \brief converts an expression to a string representation
///
/// \param expr the expression to convert
///
/// \return a string representation of the expression
//////////////////////////////////////////////////////////////////////////
char* EXPR_TO_STRING(const Expression* expr);


//////////////////////////////////////////////////////////////////////////
/// \brief frees the memory used by the expression pool and all expressions within it
/// recursively
///
/// \param pool the expression pool to free
//////////////////////////////////////////////////////////////////////////
void ExpressionPoolFree(ExpressionPool* pool);

#endif  // INCLUDE_LAMBDA_EXPR_H_
