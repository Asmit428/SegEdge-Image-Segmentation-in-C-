#include "blurring.h"
// 1 2
// 2 3
// 2 3
// 3 2   3,1   7

//1 2
//2 3
int dist(int r1,int g1,int b1,int r2,int g2,int b2){
    return sqrt(pow(r1-r2,2)+pow(g1-g2,2)+pow(b1-b2,2));
}

vector<vector<int>> setEdges(ppm& img){
    vector<vector<int>> edges;
    int h=img.get_height();
    int w=img.get_width();
    vector<pixel> pixels=img.get_pixels();
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            int a=(i*w+j);
            int r1=pixels[a].r-'0';
            int g1=pixels[a].g-'0';
            int b1=pixels[a].b-'0';
            if(j<w-1){
                int b=a+1;
                int r2=pixels[b].r-'0';
                int g2=pixels[b].g-'0';
                int b2=pixels[b].b-'0';
                edges.push_back({dist(r1,g1,b1,r2,g2,b2),a,b});
            }
            if(i<h-1){
                int b=(i+1)*w+j;
                int r2=pixels[b].r-'0';
                int g2=pixels[b].g-'0';
                int b2=pixels[b].b-'0';
                edges.push_back({dist(r1,g1,b1,r2,g2,b2),a,b});
            }
            if(i<h-1 && j<w-1){
                int b=(i+1)*w+j+1;
                int r2=pixels[b].r-'0';
                int g2=pixels[b].g-'0';
                int b2=pixels[b].b-'0';
                edges.push_back({dist(r1,g1,b1,r2,g2,b2),a,b});
            }
            if(j<w-1 && i>0){
                int b=(i-1)*w+j+1;
                int r2=pixels[b].r-'0';
                int g2=pixels[b].g-'0';
                int b2=pixels[b].b-'0';
                edges.push_back({dist(r1,g1,b1,r2,g2,b2),a,b});
            }
        }
    }
    return edges;
}


int main(){
    ppm image;
    int sigma=1;
    if (image.readPPM("input.ppm"))
    {
        applyGaussianBlur(image, 2*sigma+1, sigma); // Apply 3x3 Gaussian blur with sigma=1.0
        vector<vector<int>> edges=setEdges(image);
        for(auto it:edges){
            cout<<it[0]<<" "<<it[1]<<" "<<it[2]<<endl;
        }
        //image.writePPM("blurred_output.ppm");
    }
    return 0;
}


