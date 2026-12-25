#include <bits/stdc++.h>
using namespace std;

// Find the largest perfect power <= X
int main() {
    int X;
    cin >> X;
    int ans = 1; // 1^p is always a perfect power
    // Try all bases b from 2 up to X
    for (int b = 2; b <= X; ++b) {
        int v = b * b; // Start with p=2
        while (v <= X) {
            ans = max(ans, v);
            // Prevent overflow: if v*b > X, break
            if (v > X / b) break;
            v *= b;
        }
    }
    cout << ans << endl;
    return 0;
}
