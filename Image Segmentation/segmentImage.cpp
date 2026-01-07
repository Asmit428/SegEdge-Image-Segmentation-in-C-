#include "segmentGraph.h"
using namespace std;

void checkMinSize(DSU& segment, vector<vector<int>> edges,int mini){
    for(auto it:edges){
        int a=segment.findPar(it[1]),b=segment.findPar(it[2]);
        if((a)!=(b) &&( segment.size[a]<mini  ||  segment.size[b]<mini)){
            segment.UnionBySize(a,b);
        }
    }
}

pixel getRandomRGB(){
    pixel x;
    x.r=(char)rand()%256;
    x.g=(char)rand()%256;
    x.b=(char)rand()%256;
    return x;
}

void assignRGB(ppm& img,DSU& segment){
    int h=img.get_height(),w=img.get_width();
    vector<pixel> rgbs(h*w);
    for(int i=0;i<h*w;i++) rgbs[i]=getRandomRGB();
    vector<pixel> pixels=img.get_pixels();
    unordered_map<int,int> mp;
    for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      int comp = segment.findPar(y * w + x);
      mp[comp]++;
    //cout<<comp<<" "<<rgbs[comp].r<<" "<< rgbs[comp].g<<" " <<rgbs[comp].b<<endl;
      img.set_pixel(x,y,rgbs[comp]);
    }
  }
    cout<<"Number of unique components: "<<mp.size()<<endl;

}


int main(){
    ppm image;
    int sigma=0.5;
    if (image.readPPM("input.ppm"))
    {
        smooth(image, sigma);
        vector<vector<int>> edges=setEdges(image);
        DSU segmentation=segmentGraph(image,edges,500);//K=0.5
        checkMinSize(segmentation,edges,20);//MINI SIZE=300
        assignRGB(image,segmentation);
        image.writePPM("segmentedImage7.ppm");
    }
    return 0;
}
