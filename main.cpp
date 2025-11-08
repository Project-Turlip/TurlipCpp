// main.cpp
// Starter program demonstrating TurlipCpp syntax in a small program.

#include "include/turlipcore.h"

using namespace turlip;

START {
    // print: prints values to stdout
    // Turlip: print("Welcome to TurlipCpp!")
    tprint("Welcome to TurlipCpp!");

    // input: read a line from the user
    text name = tinput("What's your name? ");
    tprint("Hello", name);

    // variables: num, text, truefalse
    num age = 0; // Turlip: num age = 0
    text ageStr = tinput("How old are you? ");
    std::istringstream(ageStr) >> age;
    tprint("You said:", age);

    // check / otherwise
    check(age >= 18, [&]{ tprint("You are an adult."); })
        .otherwise([&]{ tprint("You are a minor."); });

    // repeat
    repeat(3, [&](int i){ tprint("Counting:", i+1); });

    return 0;
}
