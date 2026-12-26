#include <bits/stdc++.h>
using namespace std;

// ABC264 B: the 15x15 grid consists of concentric square rings. The outermost
// ring (distance m=1 from the border) is black, the next white, alternating:
// a cell is black iff m = min(R, C, 16-R, 16-C) is odd.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C;
    if (!(cin >> R >> C)) return 0;
    int m = min(min(R, C), min(16 - R, 16 - C));
    cout << ((m % 2 == 1) ? "black" : "white") << '\n';
    return 0;
}
