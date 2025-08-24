#include <emscripten.h>

extern "C" {
    EMSCRIPTEN_KEEPALIVE
    void grayscale(unsigned char* pixels, int width, int height) {
        // convert image to grayscale
        for (int i = 0; i < width * height; ++i) {
            int offset = i * 4;
            unsigned char r = pixels[offset];
            unsigned char g = pixels[offset + 1];
            unsigned char b = pixels[offset + 2];
            unsigned char gray = (r + g + b) / 3;
            pixels[offset] = gray;
            pixels[offset + 1] = gray;
            pixels[offset + 2] = gray;
        }
    }
}