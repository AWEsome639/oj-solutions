#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input variables
    int H, W, h, w;
    cin >> H >> W >> h >> w;

    // Total cells: H * W
    // Painted cells:
    // - All cells in h rows: h * W
    // - All cells in w columns: w * H
    // - Cells at intersection (painted twice): h * w
    // So, painted = h*W + w*H - h*w
    // Remaining = H*W - painted

    int painted = h * W + w * H - h * w;
    int remaining = H * W - painted;

    cout << remaining << endl;
    return 0;
}
