// examples/class_demo.cpp
// Demonstrates TYPE macro for class and using self to refer to this

#include "../include/turlipcore.h"

using namespace turlip;

TYPE(Pet){
public:
    text name;
    Pet(const text& n): name(n) {}
    void speak(){ tprint(name, "says hello!"); }
};

int main(){
    Pet p("TurlipBot");
    p.speak();
    return 0;
}
