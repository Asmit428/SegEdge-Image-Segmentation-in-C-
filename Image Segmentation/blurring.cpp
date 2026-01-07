#include "ppm2.h"

vector<vector<double>> generateGaussianKernel(int ksize, double sigma)
{
    vector<vector<double>> kernel(ksize, vector<double>(ksize));
    double sum = 0.0;
    int half = ksize / 2;
    double sigma2 = 2 * sigma * sigma;

    for (int i = 0; i < ksize; i++)
    {
        for (int j = 0; j < ksize; j++)
        {
            int x = i - half, y = j - half;
            kernel[i][j] = exp(-(x * x + y * y) / sigma2) / (M_PI * sigma2);
            sum += kernel[i][j];
        }
    }

    // Normalize the kernel
    for (int i = 0; i < ksize; i++)
        for (int j = 0; j < ksize; j++)
            kernel[i][j] /= sum;

    return kernel;
}

void applyGaussianBlur(ppm &image, int ksize, double sigma)
{
    int w = image.get_width();
    int h = image.get_height();
    vector<vector<double>> kernel = generateGaussianKernel(ksize, sigma);
    vector<pixel> newPixels = image.get_pixels();

    int half = ksize / 2;

    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            double sum_r = 0.0, sum_g = 0.0, sum_b = 0.0;
            double weight = 0.0;

            for (int ki = -half; ki <= half; ki++)
            {
                for (int kj = -half; kj <= half; kj++)
                {
                    int ni = i + ki, nj = j + kj;

                    if (ni >= 0 && ni < h && nj >= 0 && nj < w)
                    {
                        double k_value = kernel[ki + half][kj + half];
                        pixel p = image.get_pixel(nj, ni);

                        sum_r += p.r * k_value;
                        sum_g += p.g * k_value;
                        sum_b += p.b * k_value;
                        weight += k_value;
                    }
                }
            }

            pixel newPixel;
            newPixel.r = round(sum_r / weight);
            newPixel.g = round(sum_g / weight);
            newPixel.b = round(sum_b / weight);
            newPixels[i * w + j] = newPixel;
        }
    }

    // Update image with blurred pixels
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++)
            image.set_pixel(j, i, newPixels[i * w + j]);
}

int main()
{
    ppm image;
    int sigma=1;
    if (image.readPPM("input.ppm"))
    {
        applyGaussianBlur(image, 2*sigma+1, sigma); // Apply 3x3 Gaussian blur with sigma=1.0
        image.writePPM("blurred_output.ppm");
    }
    return 0;
}
