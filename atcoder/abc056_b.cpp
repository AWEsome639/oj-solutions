#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // W: width of rectangles, a: left of first, b: left of second
    int W, a, b;
    cin >> W >> a >> b;

    // compute right ends
    int a_right = a + W;
    int b_right = b + W;

    // if they overlap or touch, distance is 0
    if (a_right >= b && b_right >= a) {
        cout << 0 << endl;
    } else {
        // otherwise, distance is the gap between them
        cout << max(a - b_right, b - a_right) << endl;
    }

    return 0;
}
