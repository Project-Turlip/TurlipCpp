// examples/simple_loop.cpp
// Demonstrates repeat() and loop_while() helpers.

#include "../include/turlipcore.h"

using namespace turlip;

int main(){
    tprint("repeat 5 times:");
    repeat(5, [](int i){ tprint("i =", i); });

    tprint("loop_while demo (count down):");
    int n = 3;
    loop_while([&]{ return n > 0; }, [&]{ tprint("n =", n); --n; });
    return 0;
}
