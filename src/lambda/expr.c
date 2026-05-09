#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lambda/expr.h"
#include "string_builder/StringBuilder.h"


// expression implementation
struct EXPRESSION {
    EXPR_TYPE expression_type;
    union {
        // name of variable
        struct VAR_EXPR {
            const char* name;
        } var;
        // function that holds name and expression body
        struct FUNC_EXPR {
            const char* arg;
            Expression* body;
        } func;
        // expression application
        // where rhs is applied to lhs
        // lhs(rhs) or on lambda (lhs rhs)
        struct APP_EXPR{
            Expression* lhs;
            Expression* rhs;
        } app;
    } as;
};

typedef struct ExpressionPool {
    Expression* expressions;
    size_t size;
    size_t capacity;
} ExpressionPool;


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
[[nodiscard]] ExpressionPool* ExpressionPoolInit() {
    ExpressionPool* pool = malloc(sizeof(ExpressionPool));
    pool->size = 0;
    pool->capacity = 10; // initial capacity
    pool->expressions = malloc(pool->capacity * sizeof(Expression));
    assert(pool->expressions != NULL && "unable to allocate expression pool");

    return pool;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
void ExpressionPool_pushback(Expression expr, ExpressionPool* pool) {
    if (pool->size >= pool->capacity) {
        pool->capacity *= 2; // double the capacity
        pool->expressions = realloc(pool->expressions, pool->capacity * sizeof(Expression));
        assert(pool->expressions != NULL && "unable to reallocate expression pool");
    }
    pool->expressions[pool->size++] = expr;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
[[maybe_unused]] Expression* VAR_EXPR(const char* name, ExpressionPool* pool) {
    Expression var_expr      = {0};
    var_expr.expression_type = EXPR_VAR;
    // create a copy of the name string to store in the expression pool
    size_t name_len = strlen(name); // count the length of the name string
    char* name_copy = malloc(name_len + 1); // allocate memory for the copy
    assert(name_copy != NULL && "unable to allocate name string for variable expression");

    memcpy(name_copy, name, name_len); // copy the name string to the allocated memory
    name_copy[name_len] = '\0'; // null terminate the copied name string
    var_expr.as.var.name = name_copy; // assign the copied name string to the variable
    
    ExpressionPool_pushback(var_expr, pool);
    return pool->expressions + pool->size - 1;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
[[maybe_unused]] Expression* FUNC_EXPR(const char* arg, Expression* body, ExpressionPool* pool) {
    Expression func_expr = {0};

    func_expr.expression_type = EXPR_FUN;
    // func_expr.as.func.arg = strdup(arg);
    // allocate a copy of the argument name to the function expression and include the null terminator
    size_t arg_len = strlen(arg); // count the length of the argument name
    char* arg_copy = malloc(arg_len + 1); // allocate memory including space for the null terminator
    assert(arg_copy != NULL && "unable to allocate argument name for function expression");
    memcpy(arg_copy, arg, arg_len); // copy the argument name to the allocated memory
    arg_copy[arg_len] = '\0'; // null terminate the argument name
    // assign the copied argument name to the function expression
    func_expr.as.func.arg = arg_copy;
    func_expr.as.func.body = body;

    ExpressionPool_pushback(func_expr, pool);
    return pool->expressions + pool->size - 1;
}
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
[[maybe_unused]] Expression* APP_EXPR(Expression* lhs, Expression* rhs, ExpressionPool* pool) {
    Expression app_expr = {0};

    app_expr.expression_type = EXPR_APP;
    app_expr.as.app.lhs = lhs;
    app_expr.as.app.rhs = rhs;

    ExpressionPool_pushback(app_expr, pool);
    return pool->expressions + pool->size - 1;
}

bool is_valid_ident_char(char c);
// continues string counter
// count continues string using is_valid_ident_char
int count_continues_string(const char* str) {
    int count = 0;
    while (is_valid_ident_char(str[count])) {
        count++;
    }
    return count;
}


StringBuilder* inner_expr_to_string(const Expression* expr) {
    StringBuilder* result = StringBuilderInit();

    switch (expr->expression_type) {
        case EXPR_VAR: // just 'var_name'
            result = StringBuilderFromString(expr->as.var.name, strlen(expr->as.var.name));
            break;
        case EXPR_FUN: { // '(\arg. body)'
            // arg to stringbuilder
            StringBuilder* arg_sb = StringBuilderFromString(expr->as.func.arg, strlen(expr->as.func.arg));
            // recursively convert the body to stringbuilder
            StringBuilder* body_sb = inner_expr_to_string(expr->as.func.body);

            // append the lambda symbol
            StringBuilderAppendStr(result, "(\\", 2);
            // append the argument
            StringBuilderAppend(result, arg_sb);
            // append the dot
            StringBuilderAppendStr(result, ". ", 2);
            // append the body
            StringBuilderAppend(result, body_sb);
            // lastly append the closing parenthesis
            StringBuilderAppendStr(result, ")", 1);
            // free the temporary string builders
            StringBuilderFree(arg_sb);
            StringBuilderFree(body_sb);
            break;
        }
        case EXPR_APP: { // just 'lhs rhs'
            // recursively convert the lhs and rhs to string builders
            StringBuilder* lhs_sb = inner_expr_to_string(expr->as.app.lhs);
            StringBuilder* rhs_sb = inner_expr_to_string(expr->as.app.rhs);

            // append the lhs
            StringBuilderAppend(result, lhs_sb);
            // append a space to separate the lhs and rhs
            StringBuilderAppendStr(result, " ", 1);
            // append the rhs
            StringBuilderAppend(result, rhs_sb);
            // free the temporary string builders
            StringBuilderFree(lhs_sb);
            StringBuilderFree(rhs_sb);
            break;
        }
        default:break;
    }
    return result;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
char* EXPR_TO_STRING(const Expression *expr) {
    // convert the expression to a null terminated string using a string builder
    StringBuilder* sb = inner_expr_to_string(expr);
    // convert the string builder to a null terminated string and free the string builder buffer
    char* output = StringBuilderToString(sb);
    StringBuilderFree(sb);
    return output;
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
void ExpressionPoolFree(ExpressionPool* pool) {
    for (size_t i = 0; i < pool->size; i++) {
        Expression* expr = &pool->expressions[i];
        switch (expr->expression_type) {
            case EXPR_VAR:
                free((char*)expr->as.var.name); // free the duplicated name string
                break;
            case EXPR_FUN:
                free((char*)expr->as.func.arg); // free the duplicated argument name string
                // Note: we do not free the body expression here because it is managed by the pool and will be freed when the pool is freed
                break;
            case EXPR_APP:
                // Note: we do not free the lhs and rhs expressions here because they are managed by the pool and will be freed when the pool is freed
                break;
            default:break;
        }
    }
    free(pool->expressions);
    free(pool);
}
