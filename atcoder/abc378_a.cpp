#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cnt[5] = {0}, x;
    for (int i = 0; i < 4; ++i) { if (!(cin >> x)) return 0; cnt[x]++; }
    int ans = 0;
    for (int i = 1; i <= 4; ++i) ans += cnt[i] / 2;
    cout << ans << "\n";
    return 0;
}
