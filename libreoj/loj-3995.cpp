#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    string s;
    cin >> s;
    const ull B1 = 131, B2 = 137;
    vector<pair<ull, ull>> h(n + 1);
    vector<pair<int, pair<ull, ull> > > stk;
    ull h1 = 0, h2 = 0;
    h[0] = make_pair(0ULL, 0ULL);
    for (int i = 1; i <= n; ++i) {
        int c = s[i - 1] - 'a' + 1;
        if (!stk.empty() && stk.back().first == c) {
            pair<ull, ull> prev = stk.back().second;
            stk.pop_back();
            h1 = prev.first;
            h2 = prev.second;
        } else {
            stk.push_back(make_pair(c, make_pair(h1, h2)));
            h1 = h1 * B1 + c;
            h2 = h2 * B2 + c;
        }
        h[i] = make_pair(h1, h2);
    }
    sort(h.begin(), h.end());
    long long ans = 0;
    int i = 0;
    while (i <= n) {
        int j = i;
        while (j <= n && h[j] == h[i]) ++j;
        long long cnt = j - i;
        ans += cnt * (cnt - 1) / 2;
        i = j;
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
