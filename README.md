# C++ in Browser with WebAssembly (WASM)

This is a small educational/demo project showing how to run **C++ code in the browser** using **WebAssembly (WASM)** and **Emscripten**. You can call C++ functions from JavaScript, manipulate memory and images, create DOM elements, and even interact with JS classes from C++.

---

## Features

* Call C++ functions directly from JavaScript (`add`, `sub`, `greet`).
* Work with memory and manipulate images (convert a canvas image to grayscale).
* Create DOM elements from C++ using Emscripten bindings.
* Interact with JavaScript classes from C++ (create objects, call methods, get/set properties).
* Demonstrates usage of:

  * `ccall` / `cwrap` for simple C functions
  * `EMSCRIPTEN_BINDINGS` for binding C++ and JS
  * `EM_ASM` for calling JavaScript directly
  * Memory management with `_malloc` and `_free`

---

## Requirements

* **Node.js** and **npm** (for serving files locally)
* **Git**
* **Emscripten SDK (emsdk)** installed

---

## Setup

### 1. Install Emscripten

#### Linux/macOS

```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk

./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

#### Windows (PowerShell)

```powershell
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk

.\emsdk install latest
.\emsdk activate latest
.\emsdk_env.bat
```

---

### 2. Build C++ modules

```bash
# Math module
emcc math.cpp -O3 -s WASM=1 --no-entry \
  -s EXPORT_NAME="MathModule" -s EXPORT_ES6=1 -s MODULARIZE=1 \
  -s "EXPORTED_RUNTIME_METHODS=['ccall','cwrap']" \
  -s "EXPORTED_FUNCTIONS=['_malloc','_free']" \
  -o math.js

# Image module
emcc image.cpp -O3 -s WASM=1 --no-entry \
  -s EXPORT_NAME="ImageModule" -s EXPORT_ES6=1 -s MODULARIZE=1 \
  -s EXPORTED_FUNCTIONS="['_malloc','_free','_grayscale']" \
  -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap','HEAPU8']" \
  -o image.js

# Div module
emcc div.cpp -O3 -s WASM=1 --no-entry \
  -s EXPORT_NAME="DivModule" -s EXPORT_ES6=1 -s MODULARIZE=1 \
  --bind \
  -o div.js

# Person module (JS class interaction)
emcc person.cpp -O3 -s WASM=1 --no-entry \
  -s EXPORT_NAME="PersonModule" -s EXPORT_ES6=1 -s MODULARIZE=1 \
  --bind \
  -o person.js
```

---

## How to Run

1. Serve the project folder with a local server (e.g., using `live-server` or `python -m http.server`):

```bash
npx live-server
# or
python -m http.server 8080
```

2. Open `index.html` in your browser.

3. Interact with the demo:

   * **Math C++ functions**: Click "Run Math Cpp" to call `add`, `sub`, and `greet`.
   * **Image processing**: Click "Make grayscale" to convert the canvas image.
   * **DOM manipulation**: Enter text and click "Create div with C++".
   * **JS class interaction**: Click "Create Person" to interact with a JS class from C++.

---

## Project Structure

```
.
├── math.cpp         # Simple math functions (add, sub, greet)
├── image.cpp        # Image processing (grayscale)
├── div.cpp          # DOM manipulation from C++
├── person.cpp       # Interacting with JS classes
├── index.html       # Demo UI
├── math.js          # WASM module generated from math.cpp
├── image.js         # WASM module generated from image.cpp
├── div.js           # WASM module generated from div.cpp
└── person.js        # WASM module generated from person.cpp
```

---

## Useful References

* [Emscripten Documentation](https://emscripten.org/docs/)
* [WebAssembly Introduction](https://webassembly.org/docs/)
* [Interacting with JS from C++](https://emscripten.org/docs/porting/connecting_cpp_and_javascript/embind.html)

---

## License

This project is for educational purposes. Feel free to experiment and modify.