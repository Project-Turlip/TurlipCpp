// examples/print_input.cpp
// Demonstrates printing and reading input using TurlipCpp helpers.

#include "../include/turlipcore.h"

using namespace turlip;

int main(){
    tprint("Example: print and input");
    text fav = tinput("What's your favorite thing? ");
    tprint("Nice! You like:", fav);
    return 0;
}
