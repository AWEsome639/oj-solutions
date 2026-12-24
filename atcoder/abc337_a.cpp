#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long sx = 0, sy = 0;
    for (int i = 0; i < N; ++i) { long long x, y; cin >> x >> y; sx += x; sy += y; }
    if (sx > sy) cout << "Takahashi\n";
    else if (sx < sy) cout << "Aoki\n";
    else cout << "Draw\n";
    return 0;
}
