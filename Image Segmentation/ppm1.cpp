#include <bits/stdc++.h>
#include<fstream>
using namespace std;


typedef struct
{
    char r;
    char g;
    char b;

}pixel;

class ppm
{
private:

    int w;
    int h;
    int max_color;

    vector<pixel> pixels;

public:

    ppm(){}

    void set_height(int x)
    {
        h = x;
    }

    void set_width(int x)
    {
        w = x;
    }

    void set_max_color(int x)
    {
        max_color = x;
    }

    void remove_comments(ifstream &file)
    {
        char c;
        string s;
        file>>c;
        while(c=='#')
        {
            getline(file,s);
            file>>c;
        }
        file.putback(c);
    }

    ppm* readPPM(string filename)
    {
        ifstream file(filename,ios::in | ios::binary);

        if(!file.is_open())
        {
            cout<<"Error in opening file";
            return nullptr;
        }

        ppm* image = new ppm();

        remove_comments(file);

        string s;

        getline(file,s); //P6;

        getline(file,s,' '); // w;

        image->set_width(stoi(s));

        getline(file,s); //h

        image->set_height(stoi(s));

        getline(file,s);//max_color

        image->set_max_color(stoi(s));


        int im_size = image->w * image->h;

        image->pixels.resize(im_size);


        for(int i=0;i<im_size;i++) //pixels
        {
            file.read(&image->pixels[i].r,1);
            file.read(&image->pixels[i].g,1);
            file.read(&image->pixels[i].b,1);
        }

        return image;

    }

    void writePPM(string filename)
    {
        ofstream file(filename, ios::out | ios::binary);

        if(!file.is_open())
        {
            cout<<"error in opening";
        }

        file << "P6\n";
        file << w << " " << h <<"\n";
        file << max_color<<"\n";


        for(int i=0;i<w*h;i++)
        {
            file.write(&pixels[i].r,1);
            file.write(&pixels[i].g,1);
            file.write(&pixels[i].b,1);
        }
        cout<<"file saved";
    }

};

int main()
{
    ppm image;

    ppm* my_image = image.readPPM("input.ppm");

    my_image->writePPM("my_image2.ppm");





}
