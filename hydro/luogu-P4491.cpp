#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1004535809;
const int G = 3;

int modpow(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

void ntt(vector<int> &a, bool inv) {
    int n = (int)a.size();

    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modpow(G, (MOD - 1) / len);
        if (inv) wlen = modpow(wlen, MOD - 2);

        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            ll w = 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + half] % MOD);

                int x = u + v;
                if (x >= MOD) x -= MOD;

                int y = u - v;
                if (y < 0) y += MOD;

                a[i + j] = x;
                a[i + j + half] = y;

                w = w * wlen % MOD;
            }
        }
    }

    if (inv) {
        int ninv = modpow(n, MOD - 2);
        for (int &x : a) {
            x = (int)((ll)x * ninv % MOD);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, S;
    if (!(cin >> N >> M >> S)) return 0;

    vector<int> W(M + 1);
    for (int i = 0; i <= M; i++) {
        cin >> W[i];
    }

    int L = min(M, N / S);
    int maxF = max(L, S);

    vector<int> fact(maxF + 1), invfact(maxF + 1), inv(maxF + 1);

    fact[0] = 1;
    for (int i = 1; i <= maxF; i++) {
        fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    }

    invfact[maxF] = modpow(fact[maxF], MOD - 2);
    for (int i = maxF; i >= 1; i--) {
        invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);
    }

    inv[1] = 1;
    for (int i = 2; i <= maxF; i++) {
        inv[i] = (int)(MOD - (ll)(MOD / i) * inv[MOD % i] % MOD);
    }

    vector<int> g(L + 1);

    ll comb = 1;
    ll pos = 1;
    int invFactS = invfact[S];

    for (int i = 0; i <= L; i++) {
        if (i > 0) {
            comb = comb * (M - i + 1) % MOD * inv[i] % MOD;

            int start = N - (i - 1) * S;
            ll term = 1;
            for (int j = 0; j < S; j++) {
                term = term * (start - j) % MOD;
            }
            term = term * invFactS % MOD;
            pos = pos * term % MOD;
        }

        int rem = N - i * S;
        ll pw = modpow(M - i, rem);

        g[i] = (int)(comb * pos % MOD * pw % MOD);
    }

    int sz = 1;
    while (sz < 2 * L + 1) sz <<= 1;

    vector<int> A(sz, 0), B(sz, 0);

    for (int i = 0; i <= L; i++) {
        A[L - i] = (int)((ll)g[i] * fact[i] % MOD);

        int bi = invfact[i];
        if (i & 1) bi = (MOD - bi) % MOD;
        B[i] = bi;
    }

    ntt(A, false);
    ntt(B, false);

    for (int i = 0; i < sz; i++) {
        A[i] = (int)((ll)A[i] * B[i] % MOD);
    }

    ntt(A, true);

    int ans = 0;

    for (int k = 0; k <= L; k++) {
        ll c = A[L - k];
        int add = (int)((ll)W[k] * c % MOD * invfact[k] % MOD);

        ans += add;
        if (ans >= MOD) ans -= MOD;
    }

    cout << ans << '\n';

    return 0;
}
