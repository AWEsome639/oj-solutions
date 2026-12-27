#include <bits/stdc++.h>
using namespace std;

// UNIR - radius of two equal externally tangent circles
// Input: T test cases, each with x1 y1 x2 y2
// Output: For each case, print r = sqrt((x1-x2)^2 + (y1-y2)^2) / 2 with 6 decimals

int main() {
    int T;
    cin >> T;
    while (T--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        long long dx = x1 - x2;
        long long dy = y1 - y2;
        double dist = sqrt(dx * dx + dy * dy);
        double r = dist / 2.0;
        printf("%.6f\n", r);
    }
    return 0;
}
