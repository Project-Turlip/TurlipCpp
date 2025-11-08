// turlipcore.cpp
// Implementations for core TurlipCpp helpers declared in turlipcore.h

#include "../include/turlipcore.h"

namespace turlip {

// Helper to stream variadic arguments separated by spaces
namespace {
    template<typename T>
    void stream_one(std::ostream& os, T&& t) {
        os << std::forward<T>(t);
    }

    template<typename T, typename... Rest>
    void stream_one(std::ostream& os, T&& t, Rest&&... rest) {
        os << std::forward<T>(t) << ' ';
        stream_one(os, std::forward<Rest>(rest)...);
    }
}

// Note: tprint template is implemented in the header to avoid linker errors

text tinput(const text& prompt) {
    if (!prompt.empty()) std::cout << prompt;
    text line;
    std::getline(std::cin, line);
    return line;
}

IfBuilder::IfBuilder(bool cond, std::function<void()> thenFunc)
    : executed_(false) {
    if (cond) {
        thenFunc();
        executed_ = true;
    }
}

IfBuilder& IfBuilder::otherwise(std::function<void()> elseFunc) {
    if (!executed_) elseFunc();
    return *this;
}

IfBuilder check(bool cond, std::function<void()> thenFunc) {
    return IfBuilder(cond, thenFunc);
}

} // namespace turlip

// Notes about implementation:
// - tprint is a simple variadic helper that builds a string via ostringstream.
// - tinput uses std::getline and returns the raw line to allow beginner parsing.
// - IfBuilder captures 'then' immediately if condition true; otherwise,
//   .otherwise() will run the provided else lambda.

