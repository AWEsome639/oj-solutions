#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int M, H;
ll freeMemo[12][55][55];
bool freeInit[12][55][55];

// tight=0: remaining positions pos..M-1 are fully free, current sums s1, s2
ll freeDfs(int pos, int s1, int s2) {
    if (pos == M) return (s1 == s2) ? 1LL : 0LL;
    if (freeInit[pos][s1][s2]) return freeMemo[pos][s1][s2];
    ll res = 0;
    for (int d = 0; d <= 9; ++d) {
        int ns1 = s1 + (pos < H ? d : 0);
        int ns2 = s2 + (pos < H ? 0 : d);
        res += freeDfs(pos + 1, ns1, ns2);
    }
    freeInit[pos][s1][s2] = true;
    return freeMemo[pos][s1][s2] = res;
}

// count lucky numbers in [0, x] with fixed M digits (leading zeros allowed)
ll countUpTo(ll x) {
    if (x < 0) return 0;
    ll limit = 1;
    for (int j = 0; j < M; ++j) limit *= 10;
    if (x >= limit) return freeDfs(0, 0, 0);
    string s = to_string(x);
    if ((int)s.size() < M) s = string(M - s.size(), '0') + s;
    ll res = 0;
    int s1 = 0, s2 = 0;
    for (int pos = 0; pos < M; ++pos) {
        int lim = s[pos] - '0';
        for (int d = 0; d < lim; ++d) {
            int ns1 = s1 + (pos < H ? d : 0);
            int ns2 = s2 + (pos < H ? 0 : d);
            res += freeDfs(pos + 1, ns1, ns2);
        }
        if (pos < H) s1 += lim; else s2 += lim;
    }
    if (s1 == s2) ++res;  // x itself
    return res;
}

ll gcd(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        string sa, sb;
        ll k;
        cin >> sa >> sb >> k;
        M = (int)sa.size();
        H = M / 2;
        memset(freeInit, 0, sizeof(freeInit));
        ll a = stoll(sa), b = stoll(sb);
        ll B = b - a + 1;
        ll total = 0;
        for (ll i = 0; i < k; ++i) {
            total += countUpTo(b + i) - countUpTo(a - 1 + i);
        }
        ll g = gcd(total, B);
        ll num = total / g, den = B / g;
        if (den == 1) cout << num << '\n';
        else cout << num << '/' << den << '\n';
    }
    return 0;
}
