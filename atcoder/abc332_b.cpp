#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K, G, M;
    if (!(cin >> K >> G >> M)) return 0;
    int glass = 0, mug = 0;
    for (int i = 0; i < K; ++i) {
        if (glass == G) glass = 0;
        else if (mug == 0) mug = M;
        else { int t = min(G - glass, mug); glass += t; mug -= t; }
    }
    cout << glass << ' ' << mug << "\n";
    return 0;
}
