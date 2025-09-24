#ifndef IMAGELOADER_HPP
#define IMAGELOADER_HPP

#include "stb_image.h"

#include <vector>
#include <string>
#include <iostream>

struct RGB8 { unsigned char r,g,b; };

class ImageLoader {
public:
    int width = 0;
    int height = 0;
    int channels = 0; // after forcing 3
    std::vector<RGB8> pixels;

    ImageLoader() {}

    bool load(const std::string &path) {
        int w,h,c;
        unsigned char *data = stbi_load(path.c_str(), &w, &h, &c, 3);
        if (!data) {
            std::cerr << "Erreur stb_image load: " << path << " -> " << stbi_failure_reason() << "\n";
            return false;
        }
        width = w; height = h; channels = 3;
        pixels.resize(width * height);
        for (int i=0;i<width*height;i++){
            pixels[i].r = data[3*i + 0];
            pixels[i].g = data[3*i + 1];
            pixels[i].b = data[3*i + 2];
        }
        stbi_image_free(data);
        return true;
    }

    RGB8 getPixel(int x, int y) const {
        if (x < 0) x = 0; if (x >= width) x = width - 1;
        if (y < 0) y = 0; if (y >= height) y = height - 1;
        return pixels[y * width + x];
    }

    std::vector<unsigned char> toGray() const {
        std::vector<unsigned char> gray(width * height);
        for (int i=0;i<width*height;i++){
            double lum = 0.299 * pixels[i].r + 0.587 * pixels[i].g + 0.114 * pixels[i].b;
            gray[i] = (unsigned char)(std::min(255.0, std::max(0.0, lum + 0.5)));
        }
        return gray;
    }

    // Resize image to targetW x targetH in grayscale
    std::vector<uint8_t> resizeGray(int targetW, int targetH) const {
        auto gray = toGray();
        std::vector<uint8_t> resized(targetW * targetH, 0);
        for(int y=0; y<targetH; y++){
            for(int x=0; x<targetW; x++){
                int srcX = x * width / targetW;
                int srcY = y * height / targetH;
                resized[y*targetW + x] = gray[srcY*width + srcX];
            }
        }
        return resized;
    }
};

#endif // IMAGELOADER_HPP
