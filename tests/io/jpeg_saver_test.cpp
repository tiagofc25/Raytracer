#include <filesystem>
#include <string>

#include <catch2/catch_test_macros.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "image/image.h"
#include "io/jpeg_saver.h"

TEST_CASE("A JPEG written by JpegSaver can be read back with its size and colours") {
    // 16 x 8: left half red, right half blue. JPEG loses a little, so colours are compared roughly.
    Image image(16, 8);
    for (unsigned int y = 0; y < 8; ++y) {
        for (unsigned int x = 0; x < 16; ++x) {
            image.setPixel(x, y, x < 8 ? Colour(1, 0, 0) : Colour(0, 0, 1));
        }
    }
    std::string path = (std::filesystem::temp_directory_path() / "raytracer_jpeg_saver_test.jpg").string();

    JpegSaver saver;
    saver.save(image, path);

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 3);
    REQUIRE(pixels != nullptr);
    REQUIRE(width == 16);
    REQUIRE(height == 8);

    unsigned char* left = pixels + (4 * 16 + 2) * 3;    // pixel (2, 4)
    unsigned char* right = pixels + (4 * 16 + 13) * 3;  // pixel (13, 4)
    REQUIRE(left[0] > 200);
    REQUIRE(left[2] < 60);
    REQUIRE(right[0] < 60);
    REQUIRE(right[2] > 200);

    stbi_image_free(pixels);
    std::filesystem::remove(path);
}

TEST_CASE("JpegSaver throws when the file cannot be written") {
    Image image(2, 2);
    JpegSaver saver;

    REQUIRE_THROWS(saver.save(image, "/no/such/folder/image.jpg"));
}
