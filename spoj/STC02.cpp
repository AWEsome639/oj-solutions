#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string s;
    if (!(cin >> n >> s)) return 0;
    string t(n, '0');
    for (int i = 0; i < n; ++i) t[i] = char('0' + ((s[i] - '0') ^ (i & 1)));
    vector<int> d2(n, 0);
    long long ans = 0;
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && t[i - k - 1] == t[i + k]) ++k;
        d2[i] = k;
        ans += k;
        if (i + k - 1 > r) { l = i - k; r = i + k - 1; }
    }
    cout << ans << '\n';
    return 0;
}
