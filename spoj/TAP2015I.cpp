#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const int MOD1 = 1000000007, MOD2 = 1000000009;
static const ll BASE = 911382323LL;
static const int MAXP = 2100;
static int pw1[MAXP], pw2[MAXP], ipw1[MAXP], ipw2[MAXP];
static ll modpow(ll a, ll e, int mod) { ll r = 1; a %= mod; while (e) { if (e & 1) r = r * a % mod; a = a * a % mod; e >>= 1; } return r; }
void initPow() {
    ll inv1 = modpow(BASE, MOD1 - 2, MOD1), inv2 = modpow(BASE, MOD2 - 2, MOD2);
    pw1[0] = pw2[0] = ipw1[0] = ipw2[0] = 1;
    for (int i = 1; i < MAXP; ++i) {
        pw1[i] = (ll)pw1[i-1] * BASE % MOD1;
        pw2[i] = (ll)pw2[i-1] * BASE % MOD2;
        ipw1[i] = (ll)ipw1[i-1] * inv1 % MOD1;
        ipw2[i] = (ll)ipw2[i-1] * inv2 % MOD2;
    }
}
struct Info {
    int n;
    vector<int> prev, dist, nxt;
    void build(const string& s) {
        n = (int)s.size();
        int lastocc[26]; fill(lastocc, lastocc + 26, -1);
        for (int p = 0; p < n; ++p) lastocc[s[p] - 'a'] = p;
        int last[26];
        for (int c = 0; c < 26; ++c) last[c] = (lastocc[c] >= 0) ? lastocc[c] - n : -1000000000;
        prev.assign(2 * n, -1000000000); dist.assign(2 * n, 0); nxt.assign(n, 1000000000);
        for (int p = 0; p < 2 * n; ++p) {
            int c = s[p % n] - 'a';
            int pr = last[c];
            prev[p] = pr;
            dist[p] = (pr >= 0) ? (p - pr) : 0;
            last[c] = p;
        }
        fill(last, last + 26, 1000000000);
        for (int p = 2 * n - 1; p >= 0; --p) {
            int c = s[p % n] - 'a';
            if (p < n) nxt[p] = last[c];
            last[c] = p;
        }
    }
};
void getHashes(const Info& in, int K, int mod, const int* pw, const int* ipw, vector<int>& hs) {
    int n = in.n;
    hs.assign(n, 0);
    ll T = 0;
    for (int p = 0; p < K; ++p) {
        if (in.prev[p] >= 0) T = (T + (ll)in.dist[p] * pw[p]) % mod;
    }
    hs[0] = (int)(T * ipw[0] % mod);
    for (int i = 0; i < n - 1; ++i) {
        int p = in.nxt[i];
        if (p <= i + K - 1 && p <= 2 * n - 2) {
            T -= (ll)in.dist[p] * pw[p] % mod;
            if (T < 0) T += mod;
        }
        int pnew = i + K;
        if (pnew <= 2 * n - 2 && in.prev[pnew] >= i + 1) {
            T += (ll)in.dist[pnew] * pw[pnew] % mod;
            if (T >= mod) T -= mod;
        }
        hs[i + 1] = (int)(T * ipw[i + 1] % mod);
    }
}
int main() {
    initPow();
    int N;
    while (scanf("%d", &N) == 1) {
        static char b1[1005], b2[1005];
        scanf("%s %s", b1, b2);
        string A(b1), B(b2);
        Info ia, ib; ia.build(A); ib.build(B);
        vector<int> ha1, ha2, hb1, hb2;
        auto check = [&](int K) -> bool {
            if (K <= 0) return true;
            getHashes(ia, K, MOD1, pw1, ipw1, ha1);
            getHashes(ia, K, MOD2, pw2, ipw2, ha2);
            getHashes(ib, K, MOD1, pw1, ipw1, hb1);
            getHashes(ib, K, MOD2, pw2, ipw2, hb2);
            unordered_set<ull> st;
            st.reserve((size_t)N * 2 + 10);
            for (int i = 0; i < N; ++i) {
                ull key = ((ull)(unsigned)hb1[i] << 32) | (unsigned)hb2[i];
                st.insert(key);
            }
            for (int i = 0; i < N; ++i) {
                ull key = ((ull)(unsigned)ha1[i] << 32) | (unsigned)ha2[i];
                if (st.find(key) != st.end()) return true;
            }
            return false;
        };
        int lo = 0, hi = N;
        while (lo < hi) {
            int mid = (lo + hi + 1) >> 1;
            if (check(mid)) lo = mid; else hi = mid - 1;
        }
        printf("%d\n", lo);
    }
    return 0;
}
