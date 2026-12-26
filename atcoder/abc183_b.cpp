#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input variables
    int S_x, S_y, G_x, G_y;
    cin >> S_x >> S_y >> G_x >> G_y;

    // The reflection of (G_x, G_y) over x-axis is (G_x, -G_y)
    // The line from (S_x, S_y) to (G_x, -G_y) intersects x-axis at y=0
    // Equation: (x - S_x) / (G_x - S_x) = (0 - S_y) / (-G_y - S_y)
    // Solve for x:
    // (x - S_x) = (G_x - S_x) * ( -S_y ) / ( -G_y - S_y )
    // (x - S_x) = (G_x - S_x) * S_y / (G_y + S_y)
    // x = S_x + (G_x - S_x) * S_y / (G_y + S_y)

    double x = S_x + (double)(G_x - S_x) * S_y / (G_y + S_y);

    // Output with sufficient precision
    cout << fixed << setprecision(10) << x << endl;

    return 0;
}
