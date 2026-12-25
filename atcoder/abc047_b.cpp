#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read W, H, N
    int W, H, N;
    cin >> W >> H >> N;

    // Initialize the white region as the whole rectangle
    int x_left = 0, x_right = W;
    int y_bottom = 0, y_top = H;

    // Process each painting operation
    for (int i = 0; i < N; ++i) {
        int x, y, a;
        cin >> x >> y >> a;
        if (a == 1) {
            // Paint x < x_i: white region must have x >= x_i
            x_left = max(x_left, x);
        } else if (a == 2) {
            // Paint x > x_i: white region must have x <= x_i
            x_right = min(x_right, x);
        } else if (a == 3) {
            // Paint y < y_i: white region must have y >= y_i
            y_bottom = max(y_bottom, y);
        } else if (a == 4) {
            // Paint y > y_i: white region must have y <= y_i
            y_top = min(y_top, y);
        }
    }

    // Calculate the area of the remaining white region
    int width = max(0, x_right - x_left);
    int height = max(0, y_top - y_bottom);
    cout << width * height << endl;

    return 0;
}
