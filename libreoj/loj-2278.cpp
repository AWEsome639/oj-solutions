#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll M1 = 1000000007, M2 = 1000000009, B = 131;

int K, n;
string s;
vector<ll> pw1, pw2;

struct Hash {
    vector<ll> h1, h2;
    Hash() {}
    Hash(const string &t) {
        int m = (int)t.size();
        h1.resize(m + 1, 0); h2.resize(m + 1, 0);
        for (int i = 0; i < m; i++) {
            h1[i+1] = (h1[i] * B + t[i]) % M1;
            h2[i+1] = (h2[i] * B + t[i]) % M2;
        }
    }
    pair<ll,ll> get(int l, int r) const { // [l,r)
        ll x1 = (h1[r] - h1[l] * pw1[r-l] % M1 + M1) % M1;
        ll x2 = (h2[r] - h2[l] * pw2[r-l] % M2 + M2) % M2;
        return {x1, x2};
    }
};

int lcp(const Hash &hp, int pa, const Hash &hs, int sb, int maxLen) {
    int lo = 0, hi = maxLen;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (hp.get(pa, pa+mid) == hs.get(sb, sb+mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> K >> s;
    n = (int)s.size();
    int mx = n + 5;
    pw1.resize(mx + 1); pw2.resize(mx + 1);
    pw1[0] = pw2[0] = 1;
    for (int i = 1; i <= mx; i++) {
        pw1[i] = pw1[i-1] * B % M1;
        pw2[i] = pw2[i-1] * B % M2;
    }
    Hash hs(s);
    int q; cin >> q;
    while (q--) {
        string p; cin >> p;
        int m = (int)p.size();
        if (m > n) { cout << 0 << "\n"; continue; }
        if (m <= K) { cout << n - m + 1 << "\n"; continue; }
        Hash hp(p);
        int ans = 0;
        for (int t = 0; t + m <= n; t++) {
            int L = lcp(hp, 0, hs, t, m);
            if (L >= m) { ans++; continue; }
            int nxt = L + K;
            if (nxt >= m) { ans++; continue; }
            int L2 = lcp(hp, nxt, hs, t + nxt, m - nxt);
            if (L2 >= m - nxt) ans++;
        }
        cout << ans << "\n";
    }
    return 0;
}
// Time: O((n+sum|p|) log n), Memory: O(n+sum|p|)
