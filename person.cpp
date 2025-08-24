#include <emscripten/bind.h>
#include <emscripten/val.h>
#include <string>

using namespace emscripten;

// Create JS class instance
val createPerson(std::string name, int age) {
    val Person = val::global("Person");  // Get class from JS
    return Person.new_(name, age);       // create new Person(name, age)
}

// Call JS class method
std::string greet(val person) {
    return person.call<std::string>("greet");
}

// Get and set properties
void setAge(val person, int age) {
    person.set("age", age);
}

int getAge(val person) {
    return person["age"].as<int>();
}

EMSCRIPTEN_BINDINGS(my_module) {
    function("createPerson", &createPerson);
    function("greet", &greet);
    function("setAge", &setAge);
    function("getAge", &getAge);
}
