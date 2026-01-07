#include "blurring.h"
#ifndef PIXELTOGRAPH.H
#define PIXELTOGRAPH.H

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




#endif
