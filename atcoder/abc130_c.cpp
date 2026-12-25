#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    long long W, H, x, y;
    cin >> W >> H >> x >> y;

    // Calculate total area
    double area = W * H / 2.0;

    // Check if (x, y) is exactly at the center
    // If so, there are infinitely many ways to cut through (x, y) to split the rectangle into two equal areas
    int multiple = (x * 2 == W && y * 2 == H) ? 1 : 0;

    // Output with 9 decimal places
    cout << fixed << setprecision(9) << area << " " << multiple << endl;

    return 0;
}
