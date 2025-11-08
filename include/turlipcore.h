// turlipcore.h
// Core definitions and helper functions for TurlipCpp
// This header provides beginner-friendly types and small helpers
// that map readable "Turlip" syntax to standard C++ constructs.
//
// What it does in C++:
// - Defines simple type aliases (num, text, truefalse)
// - Declares print/input helpers, control-flow builders and small macros
// How the TurlipCpp syntax maps to standard C++:
// - print(...) -> tprint(...)
// - input(prompt) -> tinput(prompt)
// - num/text/truefalse -> aliases for double/std::string/bool
// - check(cond, then_lambda).otherwise(else_lambda) -> if/else
// - repeat(n, lambda) -> for loop
// - loop_while(cond_lambda, body_lambda) -> while loop
// - DO(name, (args)) { ... } -> defines a lambda function named 'name'
// - START -> int main()
// - TYPE(Name) -> class Name
// - self -> (*this)
// Limitations/notes for beginners:
// - This is a small wrapper for readability and teaching. It doesn't
//   change C++ semantics. Macros are used for some sugar; learn their
//   expansions as you progress.

#ifndef TURLIPCORE_H
#define TURLIPCORE_H

#include <iostream>
#include <string>
#include <functional>
#include <sstream>

namespace turlip {

// Basic type aliases
// num   -> double (for numbers)
// text  -> std::string (for text)
// truefalse -> bool (for boolean)
using num = double;
using text = std::string;
using truefalse = bool;

// Print helper
// Turlip syntax: print("Hello", name)
// Maps to C++: turlip::tprint(...)
// Notes: Variadic template that streams values separated by spaces, then a newline.
template<typename... Args>
void tprint(Args&&... args) {
    // Simple variadic print: stream values separated by spaces, then newline.
    std::ostringstream oss;
    // Helper lambda to expand parameter pack
    auto stream_one = [&](auto&& value){ oss << std::forward<decltype(value)>(value); };
    // Use initializer list expansion to evaluate streaming with spaces
    bool first = true;
    (void)std::initializer_list<int>{( (void)(first ? (stream_one(std::forward<Args>(args)), first = false) : (oss << ' ', stream_one(std::forward<Args>(args)))), 0)... };
    std::cout << oss.str() << std::endl;
}

// Input helper
// Turlip syntax: input("Your name: ")
// Maps to C++: turlip::tinput(prompt)
// Notes: Prints prompt (if non-empty) then returns a whole line as text.
text tinput(const text& prompt = "");

// IfBuilder for check(...).otherwise(...)
// Turlip syntax: check(cond, []{ /* then */ }).otherwise([]{ /* else */ });
// Maps to C++: if (cond) { then(); } else { else(); }
// Notes: 'then' executes immediately during construction if cond is true.
class IfBuilder {
public:
    // Construct and optionally run the 'then' branch immediately
    IfBuilder(bool cond, std::function<void()> thenFunc);

    // Provide an otherwise branch. If the 'then' branch already ran,
    // the 'else' branch will not run.
    IfBuilder& otherwise(std::function<void()> elseFunc);
private:
    bool executed_;
};

// Helper to start an if – returns an IfBuilder
IfBuilder check(bool cond, std::function<void()> thenFunc);

// repeat(n, lambda) – runs lambda(index) n times
// Turlip syntax: repeat(5, [](int i){ ... });
// Maps to C++: for (int i = 0; i < n; ++i) lambda(i);
template<typename F>
void repeat(int times, F f) {
    // Implementation available in header for templates
    for (int i = 0; i < times; ++i) f(i);
}

// loop_while(cond_lambda, body_lambda) – while loop wrapper
// Turlip syntax: loop_while([]{ return cond; }, []{ /* body */ });
// Maps to C++: while (cond()) { body(); }
template<typename C, typename F>
void loop_while(C cond, F body) {
    while (cond()) body();
}

} // namespace turlip

// Lightweight macros to make Turlip-like syntax possible.
// DO(name, (args)) { body }  -> creates a lambda named 'name'
#define DO(name, args) auto name = [&]args -> void

// START -> int main()
#define START int main()

// TYPE(name) -> class name
#define TYPE(name) class name

// self -> (*this) (use inside methods to refer to the instance)
#define self (*this)

#endif // TURLIPCORE_H
