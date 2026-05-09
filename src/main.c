#include "lambda/expr.h"
#include <stdio.h>
#include <assert.h>


void s(int d,...) {
    printf("%d\n", d);
}

int main(int argc, char *argv[]) {
    // printf("%s:%d\n", "meh " __FILE__, __LINE__);

    // create an expression pool that would hold the
    // expression allocations and manage the allocations

    // (void)Tokenize("");
    ExpressionPool* pool = ExpressionPoolInit();
    // test expression to string conversion
    Expression* func_expr = FUNC_EXPR("x", VAR_EXPR("y x", pool), pool);
    Expression* app_expr = FUNC_EXPR("x y" ,func_expr, pool);

    char* var_str = EXPR_TO_STRING(app_expr);
    printf("%s\n", var_str);
    ExpressionPoolFree(pool);


    return 0;
}
