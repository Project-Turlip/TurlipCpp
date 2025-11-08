// examples/function_demo.cpp
// Demonstrates DO macro to create named lambdas (functions)

#include "../include/turlipcore.h"

using namespace turlip;

int main(){
    // DO creates a named lambda. It behaves like a function variable.
    DO(greet, (const text& who)){
        tprint("Greetings,", who);
    };

    greet("visitor");
    return 0;
}
