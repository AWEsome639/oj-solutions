#include <bits/stdc++.h>
using namespace std;

// Function to compute cross product of vectors (P1->P2) x (P2->P3)
int cross(int x1, int y1, int x2, int y2, int x3, int y3) {
    int dx1 = x2 - x1, dy1 = y2 - y1;
    int dx2 = x3 - x2, dy2 = y3 - y2;
    return dx1 * dy2 - dy1 * dx2;
}

int main() {
    // Read input points in counter-clockwise order
    vector<pair<int, int>> pts(4);
    for (int i = 0; i < 4; ++i) {
        cin >> pts[i].first >> pts[i].second;
    }
    // Check cross products at each vertex
    bool convex = true;
    int prev = 0;
    for (int i = 0; i < 4; ++i) {
        int x1 = pts[i].first, y1 = pts[i].second;
        int x2 = pts[(i+1)%4].first, y2 = pts[(i+1)%4].second;
        int x3 = pts[(i+2)%4].first, y3 = pts[(i+2)%4].second;
        int cp = cross(x1, y1, x2, y2, x3, y3);
        if (cp == 0) {
            convex = false;
            break;
        }
        if (i == 0) prev = (cp > 0 ? 1 : -1);
        else if ((cp > 0 ? 1 : -1) != prev) {
            convex = false;
            break;
        }
    }
    cout << (convex ? "Yes" : "No") << endl;
    return 0;
}
