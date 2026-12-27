#include <bits/stdc++.h>
using namespace std;

// Function to compute gcd of two non-negative integers
int gcd(int a, int b) {
    while (b) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        int dx = abs(x1 - x2);
        int dy = abs(y1 - y2);
        cout << gcd(dx, dy) + 1 << '\n';
    }
    return 0;
}
