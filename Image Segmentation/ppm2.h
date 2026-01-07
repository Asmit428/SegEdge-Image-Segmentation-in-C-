

#include <bits/stdc++.h>
#include <fstream>
#ifndef PPM_H
#define PPM_H
using namespace std;

struct pixel
{
    char r;
    char g;
    char b;
};

class ppm
{
private:
    int w, h, max_color;
    vector<pixel> pixels;

public:
    ppm() {}

    void set_height(int x) { h = x; }
    void set_width(int x) { w = x; }
    void set_max_color(int x) { max_color = x; }

    int get_width() { return w; }
    int get_height() { return h; }

    void remove_comments(ifstream &file)
    {
        char c;
        string s;
        file >> c;
        while (c == '#')
        {
            getline(file, s);
            file >> c;
        }
        file.putback(c);
    }

    bool readPPM(string filename)
    {
        ifstream file(filename, ios::in | ios::binary);
        if (!file.is_open())
        {
            cout << "Error opening file\n";
            return false;
        }

        remove_comments(file);
        string s;
        getline(file, s); // P6 header

        file >> w >> h >> max_color;
        file.ignore(); // Ignore the newline

        pixels.resize(w * h);

        for (int i = 0; i < w * h; i++)
        {
            file.read(&pixels[i].r, 1);
            file.read(&pixels[i].g, 1);
            file.read(&pixels[i].b, 1);
        }

        return true;
    }

    void writePPM(string filename)
    {
        ofstream file(filename, ios::out | ios::binary);
        if (!file.is_open())
        {
            cout << "Error opening file\n";
            return;
        }

        file << "P6\n" << w << " " << h << "\n" << max_color << "\n";

        for (int i = 0; i < w * h; i++)
        {
            file.write(&pixels[i].r, 1);
            file.write(&pixels[i].g, 1);
            file.write(&pixels[i].b, 1);
        }

        cout << "File saved successfully.\n";
    }

    pixel get_pixel(int x, int y)
    {
        return pixels[y * w + x];
    }

    void set_pixel(int x, int y, pixel p)
    {
        pixels[y * w + x] = p;
    }

    void setPixelArray(vector<pixel> arr){
    pixels=arr;
    }

    vector<pixel> &get_pixels() { return pixels; }
};

#endif
