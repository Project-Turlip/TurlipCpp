// examples/variables.cpp
// Demonstrates variables: num, text, truefalse

#include "../include/turlipcore.h"

using namespace turlip;

int main(){
    num a = 3.14;
    text s = "Turlip";
    truefalse flag = true;
    tprint("num a =", a);
    tprint("text s =", s);
    tprint("truefalse flag =", (flag?"true":"false"));
    return 0;
}
