#include "io/jpeg_saver.h"

#include <algorithm>
#include <stdexcept>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace {

// From 1 (worst) to 100 (best). 90 keeps the image sharp with a small file.
const int JPEG_QUALITY = 90;

// 0..1 -> 0..255, values outside the range are clamped.
unsigned char toByte(double value) {
    double clamped = std::clamp(value, 0.0, 1.0);
    return static_cast<unsigned char>(clamped * 255.0 + 0.5);
}

}  // namespace

void JpegSaver::save(const Image& image, const std::string& path) {
    std::vector<unsigned char> rgb;
    rgb.reserve(image.width() * image.height() * 3);

    for (unsigned int y = 0; y < image.height(); ++y) {
        for (unsigned int x = 0; x < image.width(); ++x) {
            const Colour& colour = image.pixel(x, y);
            rgb.push_back(toByte(colour.r()));
            rgb.push_back(toByte(colour.g()));
            rgb.push_back(toByte(colour.b()));
        }
    }

    int written = stbi_write_jpg(path.c_str(), static_cast<int>(image.width()),
                                 static_cast<int>(image.height()), 3, rgb.data(), JPEG_QUALITY);
    if (written == 0) {
        throw std::runtime_error("Could not save " + path);
    }
}
