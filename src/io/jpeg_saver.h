#pragma once

#include "io/image_saver.h"

// Saves the image as a JPEG file, for the screening room's preview tool.
class JpegSaver : public ImageSaver {
public:
    void save(const Image& image, const std::string& path) override;
};
