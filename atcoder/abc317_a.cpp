#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, H, X;
    if (!(cin >> N >> H >> X)) return 0;
    for (int i = 1; i <= N; ++i) {
        int p; cin >> p;
        if (H + p >= X) { cout << i << "\n"; return 0; }
    }
    return 0;
}
