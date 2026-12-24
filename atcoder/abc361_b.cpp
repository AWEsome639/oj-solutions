#include <bits/stdc++.h>
using namespace std;
static bool ov(int a1, int a2, int b1, int b2) {
    return max(a1, b1) < min(a2, b2);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a, b, c, d, e, f, g, h, i, j, k, l;
    if (!(cin >> a >> b >> c >> d >> e >> f)) return 0;
    if (!(cin >> g >> h >> i >> j >> k >> l)) return 0;
    bool ok = ov(a, d, g, j) && ov(b, e, h, k) && ov(c, f, i, l);
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
