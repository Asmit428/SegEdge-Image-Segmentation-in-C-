# ImageSeg-DSU: Graph-Based Image Segmentation using Gaussian Blur & Disjoint Set Union (C++)

A classical image segmentation pipeline that models an image as a pixel-graph and groups regions using
Disjoint Set Union (Union-Find). The project applies Gaussian blur to reduce noise, constructs
adjacency-based pixel edges, and performs region clustering based on intensity thresholds.

## 🚀 Features
- Gaussian blur preprocessing to smooth noise
- Pixel-graph construction using 4- or 8-connected neighborhoods
- Disjoint Set Union (Union-Find) for region merging
- Threshold-based segmentation control
- Efficient near-linear time complexity (α(n))
- C++ implementation optimized for performance

## 🧠 Concept Overview
1. Apply Gaussian blur to the image
2. Treat each pixel as a node in a graph
3. Build weighted edges based on pixel intensity difference
4. Merge similar regions using DSU clustering
5. Output segmented image / region map

## 🛠️ Tech Stack
- C++
- OpenCV (optional, if used for image I/O or blur)
- STL + DSU (Union-Find)

## 📂 Project Structure
