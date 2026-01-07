#include "pixelToGraph.h"

#ifndef SEGMENTGRAPH.H
#define SEGMENTGRAPH.H

#define THRESHOLD(k,size) k/size


class DSU{
public:
    vector<int> parent,size;
    DSU(int n){
    parent=vector<int>(n);
    size=vector<int>(n,1);
    for(int i=0;i<n;i++) parent[i]=i;
    }

    int findPar(int node){
    if(node==parent[node]) return node;
    return parent[node]=findPar(parent[node]);
    }

    void UnionBySize(int u,int v){
    int upar_u=findPar(u);
    int upar_v=findPar(v);
    if(upar_v==upar_u) return;
    if(size[upar_v]>size[upar_u]){
        parent[upar_u]=upar_v;
        size[upar_v]+=size[upar_u];
    }else{
        parent[upar_v]=upar_u;
        size[upar_u]+=size[upar_v];
    }
    }

};
//dif(c1,c2)< MINT(C1,C2)

DSU segmentGraph(ppm& img,vector<vector<int>> edges,int k){
    int h=img.get_height();
    int w=img.get_width();
    sort(edges.begin(),edges.end());
    vector<int> thresholds(h*w,THRESHOLD(k,1));
    DSU segment(h*w);
    for(auto it:edges){
        int a=segment.findPar(it[1]),b=segment.findPar(it[2]),wt=it[0];
        if(a!=b){
            if((wt<=min(thresholds[a],thresholds[b]))){
               segment.UnionBySize(a,b);
               int par=segment.findPar(a);
               thresholds[par]=wt+THRESHOLD(k,segment.size[par]);
               }
        }
    }
    return segment;
}



#endif // SEGMENTGRAPH



