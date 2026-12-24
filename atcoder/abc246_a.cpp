#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input coordinates
    int x1, y1, x2, y2, x3, y3;
    cin >> x1 >> y1;
    cin >> x2 >> y2;
    cin >> x3 >> y3;

    // For each coordinate, the missing one is the one that appears only once
    int x4, y4;

    // For x coordinate
    if (x1 == x2) x4 = x3;
    else if (x1 == x3) x4 = x2;
    else x4 = x1;

    // For y coordinate
    if (y1 == y2) y4 = y3;
    else if (y1 == y3) y4 = y2;
    else y4 = y1;

    // Output the result
    cout << x4 << " " << y4 << endl;

    return 0;
}
