#include "ppm2.h"

#ifndef BLURRING_H
#define BLURRING_H
#define WIDTH 4.0

// Normalize mask so it integrates to one
void normalize(std::vector<float> &mask) {
    int len = mask.size();
    float sum = 0;
    for (int i = 1; i < len; i++) {
        sum += fabs(mask[i]);
    }
    sum = 2 * sum + fabs(mask[0]);
    for (int i = 0; i < len; i++) {
        mask[i] /= sum;
    }
}

// Make Gaussian filter
std::vector<float> make_fgauss(float sigma) {
    sigma = std::max(sigma, 0.01F);
    int len = (int)ceil(sigma * WIDTH) + 1;
    std::vector<float> mask(len);
    for (int i = 0; i < len; i++) {
        mask[i] = exp(-0.5 * pow(i / sigma, 2));
    }
    return mask;
}

// Convolve image with Gaussian filter
void smooth(ppm &image, float sigma) {
    std::vector<float> mask = make_fgauss(sigma);
    normalize(mask);

    int width = image.get_width();
    int height = image.get_height();
    std::vector<pixel> tmpPixels(width * height);
    std::vector<pixel> dstPixels(width * height);

    // Horizontal convolution
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float sum_r = 0.0, sum_g = 0.0, sum_b = 0.0;
            float weight = 0.0;
            for (int i = 0; i < mask.size(); i++) {
                int nx = x + i - mask.size() / 2;
                if (nx >= 0 && nx < width) {
                    pixel p = image.get_pixel(nx, y);
                    sum_r += p.r * mask[i];
                    sum_g += p.g * mask[i];
                    sum_b += p.b * mask[i];
                    weight += mask[i];
                }
            }
            pixel newPixel;
            newPixel.r = round(sum_r / weight);
            newPixel.g = round(sum_g / weight);
            newPixel.b = round(sum_b / weight);
            tmpPixels[y * width + x] = newPixel;
        }
    }

    // Vertical convolution
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float sum_r = 0.0, sum_g = 0.0, sum_b = 0.0;
            float weight = 0.0;
            for (int i = 0; i < mask.size(); i++) {
                int ny = y + i - mask.size() / 2;
                if (ny >= 0 && ny < height) {
                    pixel p = tmpPixels[ny * width + x];
                    sum_r += p.r * mask[i];
                    sum_g += p.g * mask[i];
                    sum_b += p.b * mask[i];
                    weight += mask[i];
                }
            }
            pixel newPixel;
            newPixel.r = round(sum_r / weight);
            newPixel.g = round(sum_g / weight);
            newPixel.b = round(sum_b / weight);
            dstPixels[y * width + x] = newPixel;
        }
    }

    // Update image with blurred pixels
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            image.set_pixel(x, y, dstPixels[y * width + x]);
        }
    }
}

#endif
