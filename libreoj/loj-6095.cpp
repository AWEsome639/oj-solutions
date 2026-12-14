#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<ull> a(n);
    unordered_map<ull, ull> valHash;
    mt19937_64 rng(123456789ULL);
    auto getHash = [&](ull v) {
        auto it = valHash.find(v);
        if (it != valHash.end()) return it->second;
        ull h = rng();
        valHash[v] = h;
        return h;
    };
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        a[i] = getHash(a[i]);
    }
    const ull BASE = 91138233ULL;
    vector<ull> pw(n + 2);
    pw[0] = 1;
    for (int i = 1; i <= n + 1; ++i) pw[i] = pw[i - 1] * BASE;

    unordered_map<ull, vector<int>> pos;
    if (k <= n) {
        ull cur = 0;
        for (int i = 0; i < k; ++i) cur = cur * BASE + a[i];
        pos[cur].push_back(0);
        for (int i = 1; i + k <= n; ++i) {
            cur = (cur - a[i - 1] * pw[k - 1]) * BASE + a[i + k - 1];
            pos[cur].push_back(i);
        }
    }
    while (m--) {
        int l, r;
        cin >> l >> r;
        vector<ull> pat(k);
        for (int i = 0; i < k; ++i) {
            ull v; cin >> v;
            pat[i] = getHash(v);
        }
        if (r - l + 1 < k) {
            cout << "Yes\n";
            continue;
        }
        ull hp = 0;
        for (int i = 0; i < k; ++i) hp = hp * BASE + pat[i];
        auto it = pos.find(hp);
        bool found = false;
        if (it != pos.end()) {
            const vector<int>& vec = it->second;
            int lo = l - 1, hi = r - k;
            auto lit = lower_bound(vec.begin(), vec.end(), lo);
            if (lit != vec.end() && *lit <= hi) found = true;
        }
        cout << (found ? "No" : "Yes") << "\n";
    }
    return 0;
}
// Time: O(n + m*k), Memory: O(n)
