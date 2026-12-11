#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int NMAX = 1 << 19;

static int fa[NMAX], fb[NMAX];
static int gRev[NMAX], gRt[NMAX];
static int gN, gLogN;
static ll gMod, gInvN;

ll pw(ll b, ll e, ll m) {
    ll r = 1 % m;
    b %= m;
    while (e > 0) {
        if (e & 1) r = (ll)((__int128)r * b % m);
        b = (ll)((__int128)b * b % m);
        e >>= 1;
    }
    return r;
}

void nttInit(int n, ll mod, ll g) {
    gN = n;
    gMod = mod;
    gLogN = 0;
    while ((1 << gLogN) < n) gLogN++;
    for (int i = 0; i < n; i++) {
        int r = 0;
        for (int b = 0; b < gLogN; b++)
            if (i & (1 << b)) r |= 1 << (gLogN - 1 - b);
        gRev[i] = r;
    }
    ll w = pw(g, (mod - 1) / (ll)n, mod);
    gRt[0] = 1;
    for (int i = 1; i < n; i++) gRt[i] = (int)((ll)gRt[i - 1] * w % mod);
    gInvN = pw((ll)n, mod - 2, mod);
}

void ntt(int* a, int n, bool inv) {
    ll mod = gMod;
    for (int i = 0; i < n; i++) {
        int j = gRev[i];
        if (i < j) { int t = a[i]; a[i] = a[j]; a[j] = t; }
    }
    for (int len = 1; len < n; len <<= 1) {
        int step = n / (len << 1);
        for (int i = 0; i < n; i += (len << 1)) {
            int idx = 0;
            for (int j = 0; j < len; j++, idx += step) {
                int u = a[i + j];
                int v = (int)((ll)a[i + j + len] * gRt[idx] % mod);
                int s = u + v; if (s >= mod) s -= (int)mod;
                int d = u - v; if (d < 0) d += (int)mod;
                a[i + j] = s;
                a[i + j + len] = d;
            }
        }
    }
    if (inv) {
        reverse(a + 1, a + n);
        for (int i = 0; i < n; i++) a[i] = (int)((ll)a[i] * gInvN % mod);
    }
}

/*  compute answer array modulo mod, exact integer is recovered by CRT outside  */
void solveMod(const vector<int>& cA, const vector<int>& cB, const vector<int>& cC,
              int N, int maxA, ll P, vector<ll>& out) {
    nttInit(N, P, 3);
    for (int i = 0; i < N; i++) { fa[i] = cA[i]; fb[i] = cB[i]; }
    ntt(fa, N, false);
    ntt(fb, N, false);
    vector<int> t2(N), t3(N), tba(N);
    for (int i = 0; i < N; i++) {
        ll x = fa[i];
        t2[i] = (int)(x * x % P);
        t3[i] = (int)(x * x % P * x % P);
        tba[i] = (int)(x * fb[i] % P);
    }
    ntt(t2.data(), N, true);
    ntt(t3.data(), N, true);
    ntt(tba.data(), N, true);
    ll inv2 = pw(2, P - 2, P), inv6 = pw(6, P - 2, P);
    out.assign(N, 0);
    for (int i = 0; i < N; i++) {
        /* ordered index pairs, distinct indices: A*A - (2a) */
        ll pairs = (t2[i] - (ll)cB[i]) % P; if (pairs < 0) pairs += P;
        pairs = (ll)((__int128)pairs * inv2 % P);
        /* ordered index triples, distinct indices: A^3 - 3*(A*(2a)) + 2*(3a) */
        ll trip = (t3[i] - 3LL * tba[i] % P + 2LL * (ll)cC[i]) % P;
        if (trip < 0) trip += P;
        trip = (ll)((__int128)trip * inv6 % P);
        ll s = (pairs + trip) % P;
        if (i <= maxA) { s += cA[i]; s %= P; }
        out[i] = s;
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n);
    int maxA = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        if (a[i] < 0) a[i] = 0;
        if (a[i] > maxA) maxA = a[i];
    }
    if (n == 0) return 0;
    int N = 1;
    while (N <= 3 * maxA) N <<= 1;
    if (N < 8) N = 8;
    if (N > NMAX) return 0; /* unreachable for a_i <= 4e4 (needs 3*maxA < NMAX) */

    vector<int> cA(N, 0), cB(N, 0), cC(N, 0);
    for (int i = 0; i < n; i++) {
        cA[a[i]]++;
        if (2 * a[i] < N) cB[2 * a[i]]++;
        if (3 * a[i] < N) cC[3 * a[i]]++;
    }

    const ll P1 = 998244353LL, P2 = 1004535809LL;
    vector<ll> r1, r2;
    solveMod(cA, cB, cC, N, maxA, P1, r1);
    solveMod(cA, cB, cC, N, maxA, P2, r2);

    /*  every answer is at most C(n,3)+C(n,2)+n <= 1.07e13 at n=4e4,
        so it is smaller than P1*P2 ~ 1.0027e18 and CRT recovers it exactly  */
    ll invP1 = pw(P1 % P2, P2 - 2, P2);
    string out;
    out.reserve(1 << 22);
    char buf[80];
    for (int i = 0; i < N; i++) {
        ll d = (r2[i] - r1[i]) % P2; if (d < 0) d += P2;
        ll t = (ll)((__int128)d * invP1 % P2);
        unsigned long long val = (unsigned long long)r1[i] + (unsigned long long)P1 * (unsigned long long)t;
        if (val == 0) continue;
        int len = snprintf(buf, sizeof(buf), "%d %llu\n", i, val);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
