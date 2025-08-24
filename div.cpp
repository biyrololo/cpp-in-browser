#include <emscripten/bind.h>
#include <emscripten/val.h>

using namespace emscripten;

void create_div_cpp(const std::string& parentSelector, const std::string& text) {
    // Validate
    if(!text.length()) {
        EM_ASM({ console.error("Text is empty"); });
        return;
    }
    val document = val::global("document");

    // Create div
    val div = document.call<val>("createElement", std::string("div"));
    div.set("textContent", text);

    // Find parent
    val parent = document.call<val>("querySelector", parentSelector);


    // If parent found - append
    if (!parent.isNull() && !parent.isUndefined()) {
        parent.call<void>("appendChild", div);
    } else {
        EM_ASM({ console.error("Parent not found for selector:", UTF8ToString($0)); }, parentSelector.c_str());
    }
}
// Export
EMSCRIPTEN_BINDINGS(my_module) {
    function("create_div_cpp", &create_div_cpp);
}