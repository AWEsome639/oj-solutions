#include <bits/stdc++.h>
using namespace std;

// For each n, output floor(log2(n))
int main() {
    int n;
    while (cin >> n && n) {
        int ans = 0;
        int t = n;
        // Find the highest bit set
        while (t >>= 1) ++ans;
        cout << ans << endl;
    }
    return 0;
}
