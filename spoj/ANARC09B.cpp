#include <bits/stdc++.h>
using namespace std;

static long long gcdll(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long W, H;
    while (cin >> W >> H) {
        if (W == 0 && H == 0) break;

        // Square side must be a common multiple of W and H.
        // The smallest one is lcm(W, H), so the tile count is:
        // (lcm / W) * (lcm / H) = (W / g) * (H / g)
        long long g = gcdll(W, H);
        long long ans = (W / g) * (H / g);

        cout << ans << "\n";
    }

    return 0;
}
