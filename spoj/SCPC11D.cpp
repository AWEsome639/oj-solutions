#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    while (true) {
        int a, b, c;
        cin >> a >> b >> c;
        // end condition
        if (a == 0 && b == 0 && c == 0) break;
        // put sides into a vector and sort
        vector<int> sides = {a, b, c};
        sort(sides.begin(), sides.end());
        // check right triangle
        long long x = sides[0], y = sides[1], z = sides[2];
        if (x * x + y * y == z * z) {
            cout << "right" << endl;
        } else {
            cout << "wrong" << endl;
        }
    }
    return 0;
}
