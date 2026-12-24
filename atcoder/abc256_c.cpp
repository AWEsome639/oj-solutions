#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int h1, h2, h3, w1, w2, w3;
    if (!(cin >> h1 >> h2 >> h3 >> w1 >> w2 >> w3)) return 0;
    long long ans = 0;
    for (int a = 1; a <= h1 - 2; ++a)
        for (int b = 1; a + b <= h1 - 1; ++b) {
            int c = h1 - a - b;
            for (int d = 1; d <= h2 - 2; ++d)
                for (int e = 1; d + e <= h2 - 1; ++e) {
                    int f = h2 - d - e;
                    int g = w1 - a - d;
                    int h = w2 - b - e;
                    int i = w3 - c - f;
                    if (g < 1 || h < 1 || i < 1) continue;
                    if (g + h + i != h3) continue;
                    ++ans;
                }
        }
    cout << ans << "\n";
    return 0;
}
