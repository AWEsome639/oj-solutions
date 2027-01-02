#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;

struct H128 {
    size_t operator()(__int128 v) const {
        unsigned long long lo = (unsigned long long)v;
        unsigned long long hi = (unsigned long long)(v >> 64);
        lo ^= hi * 0x9e3779b97f4a7c15ULL;
        lo += 0x9e3779b97f4a7c15ULL;
        lo = (lo ^ (lo >> 30)) * 0xbf58476d1ce4e5b9ULL;
        lo = (lo ^ (lo >> 27)) * 0x94d049bb133111ebULL;
        return (size_t)(lo ^ (lo >> 31));
    }
};

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    ll A, B, C, D, E, F;
    scanf("%lld %lld %lld %lld %lld %lld", &A, &B, &C, &D, &E, &F);
    unordered_set<__int128, H128> obs;
    obs.reserve((size_t)M * 2 + 8);
    for (int i = 0; i < M; i++) {
        ll x, y; scanf("%lld %lld", &x, &y);
        obs.insert(((__int128)x << 64) | (unsigned long long)y);
    }
    auto blocked = [&](ll x, ll y) {
        return obs.find(((__int128)x << 64) | (unsigned long long)y) != obs.end();
    };
    int W = N + 1;
    vector<int> cur(W * W, 0), nxt(W * W, 0);
    auto posOf = [&](int i, int j, int k, ll &x, ll &y) {
        int m = k - i - j;
        x = (ll)i * A + (ll)j * C + (ll)m * E;
        y = (ll)i * B + (ll)j * D + (ll)m * F;
    };
    cur[0] = 1; // k = 0, i = j = 0
    for (int k = 0; k < N; k++) {
        fill(nxt.begin(), nxt.end(), 0);
        for (int i = 0; i <= k; i++) {
            int base = i * W;
            int lim = k - i;
            for (int j = 0; j <= lim; j++) {
                int val = cur[base + j];
                if (!val) continue;
                ll x, y; posOf(i, j, k, x, y);
                // move 1
                if (!blocked(x + A, y + B)) {
                    int t = nxt[(i + 1) * W + j] + val;
                    if (t >= MOD) t -= MOD;
                    nxt[(i + 1) * W + j] = t;
                }
                // move 2
                if (!blocked(x + C, y + D)) {
                    int t = nxt[base + j + 1] + val;
                    if (t >= MOD) t -= MOD;
                    nxt[base + j + 1] = t;
                }
                // move 3
                if (!blocked(x + E, y + F)) {
                    int t = nxt[base + j] + val;
                    if (t >= MOD) t -= MOD;
                    nxt[base + j] = t;
                }
            }
        }
        cur.swap(nxt);
    }
    ll ans = 0;
    for (int i = 0; i <= N; i++) {
        int lim = N - i;
        for (int j = 0; j <= lim; j++) {
            ans += cur[i * W + j];
            if (ans >= (ll)MOD * 8) ans %= MOD;
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
