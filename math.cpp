#include <iostream>
#include <emscripten.h>

extern "C" {
    EMSCRIPTEN_KEEPALIVE 
    int add(int a, int b) {
        return a + b;
    }

    EMSCRIPTEN_KEEPALIVE 
    int sub(int a, int b) {
        return a - b;
    }

    EMSCRIPTEN_KEEPALIVE
    void greet() {
        // console.log
        std::cout << "Hello from C++ in WebAssembly!" << std::endl;
    }
}