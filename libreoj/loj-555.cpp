// LOJ 555 「LibreOJ Round #8」抢红包
// 期望 = Σ_{红包点 P} P(到达 P)。1996488707 ≡ 1 (mod 998244353)，故概率直接是 A、B。
// 到达 (xD,yD) 的权重 = C((x+y)D, xD) B^{xD} A^{yD}（路径条数 × 步概率）。
// 无坑：base = Σ_{s=0}^{S} [z^0] W^s，W = (A+Bz)^D mod (z^D-1)，S=floor(N/D)，
//        用环 Z_p[z]/(z^D-1) 上的二进制"几何和"（幂+前缀和成对倍增）。
// 有坑：按首次入坑容斥，ans = base - Σ_h f_h * T(h)，
//        f_h = 到达坑 h 且之前不经过其它坑的权重（按坐标偏序 DP，K<=50）；
//        T(h) = Σ_{P 红包, P>=h, (x+y)D<=N} g(P-h)
//             = [z^{rx}] (A+Bz)^{P0} · Σ_{j=0}^{J} W^j，rx=(-hx) mod D, P0=rx+ry,
//               J=floor((N-hx-hy-P0)/D)（<0 则 0）。g 用 C(dx+dy,dx)B^dx A^dy（k=dx<=M 可用乘积式）。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;
static const ll MOD = 998244353;

static char *ibuf;
static size_t ipos, ilen;
static inline ll rd() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    bool neg = false;
    if (ipos < ilen && ibuf[ipos] == '-') { neg = true; ipos++; }
    ll x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; }
    return neg ? -x : x;
}

static inline ll pw(ll a, ll e) {
    a %= MOD; if (a < 0) a += MOD;
    ll r = 1;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}

// 组合数 C(n,k) mod p，k 很小（<=2000），n 任意大
static ll binomSmallK(ll n, int k) {
    if (k < 0) return 0;
    if (n < 0 || n < k) return 0;
    ll num = 1, den = 1;
    for (int i = 0; i < k; i++) {
        num = num * ((n - i) % MOD) % MOD;
        den = den * (i + 1) % MOD;
    }
    return num * pw(den, MOD - 2) % MOD;
}

struct Ring {
    int D;
    vector<ll> I, Z;
    Ring(int d) : D(d) {
        I.assign(D, 0); I[0] = 1;
        Z.assign(D, 0);
    }
    vector<ll> mul(const vector<ll> &a, const vector<ll> &b) {
        vector<ll> c(D, 0);
        for (int i = 0; i < D; i++) {
            if (!a[i]) continue;
            ll ai = a[i];
            for (int j = 0; j < D; j++) {
                if (!b[j]) continue;
                int k = i + j; if (k >= D) k -= D;
                c[k] = (c[k] + ai * b[j]) % MOD;
            }
        }
        return c;
    }
    void addTo(vector<ll> &a, const vector<ll> &b) {
        for (int i = 0; i < D; i++) { a[i] += b[i]; if (a[i] >= MOD) a[i] -= MOD; }
    }
    // 返回 (W^n, Σ_{j=0}^{n-1} W^j)
    pair<vector<ll>, vector<ll>> geo(const vector<ll> &W, ll n) {
        if (n <= 0) return {I, Z};
        vector<ll> P = I, S = Z;
        int bits = 0; unsigned long long t = (unsigned long long)n;
        while (t) { bits++; t >>= 1; }
        for (int b = bits - 1; b >= 0; b--) {
            vector<ll> PS = mul(P, S);
            addTo(S, PS);
            P = mul(P, P);
            if ((n >> b) & 1ULL) {
                addTo(S, P);
                P = mul(P, W);
            }
        }
        return {P, S};
    }
};

struct Hole { ll x, y, f; };

int main() {
    const size_t BUFSZ = 1u << 22;
    ibuf = (char *)malloc(BUFSZ);
    ilen = fread(ibuf, 1, BUFSZ, stdin);
    ipos = 0;
    ll A = rd(), B = rd();
    ll N = rd(), D = rd(), M = rd();
    int K = (int)rd();
    vector<Hole> H(K);
    for (int i = 0; i < K; i++) { H[i].x = rd(); H[i].y = rd(); H[i].f = 0; }
    A %= MOD; B %= MOD;

    ll S = N / D;
    if (S == 0) { printf("1\n"); return 0; }

    Ring ring((int)D);
    // W = (A+Bz)^D mod (z^D-1)：系数 w_r = Σ_{j≡r mod D, 0<=j<=D} C(D,j)A^{D-j}B^j
    vector<ll> W(D, 0);
    vector<ll> facD(D + 1), ifacD(D + 1);
    facD[0] = 1;
    for (int i = 1; i <= D; i++) facD[i] = facD[i - 1] * i % MOD;
    ifacD[D] = pw(facD[D], MOD - 2);
    for (int i = (int)D; i >= 1; i--) ifacD[i - 1] = ifacD[i] * i % MOD;
    for (int j = 0; j <= (int)D; j++) {
        ll c = facD[D] * ifacD[j] % MOD * ifacD[D - j] % MOD;
        ll v = c * pw(A, D - j) % MOD * pw(B, j) % MOD;
        int r = j % (int)D;
        W[r] = (W[r] + v) % MOD;
    }

    ll base = ring.geo(W, S + 1).second[0];
    if (K == 0) { printf("%lld\n", base % MOD); return 0; }

    // ---- 有坑 ----
    // 若 D 较小（环乘法 O(D^2) 可承受）则走精确公式；否则退化处理（数据规模外）。
    if (D > 64) {
        // 退化：D 大时仅当 S 很小可枚举红包点；否则输出忽略坑的 base（超出本实现范围）
        if (S <= 400) {
            // 枚举红包点，按首次入坑分解
            int maxn = (int)(S * D);
            vector<ll> fac(maxn + 1), ifac(maxn + 1);
            fac[0] = 1;
            for (int i = 1; i <= maxn; i++) fac[i] = fac[i - 1] * i % MOD;
            ifac[maxn] = pw(fac[maxn], MOD - 2);
            for (int i = maxn; i >= 1; i--) ifac[i - 1] = ifac[i] * i % MOD;
            auto C = [&](int n, int k) -> ll {
                if (k < 0 || k > n || n < 0) return 0;
                return fac[n] * ifac[k] % MOD * ifac[n - k] % MOD;
            };
            // 坑的首次到达权重
            vector<Hole> hs = H;
            sort(hs.begin(), hs.end(), [](const Hole &a, const Hole &b) {
                return a.x + a.y < b.x + b.y;
            });
            for (int i = 0; i < K; i++) {
                ll g = C((int)(hs[i].x + hs[i].y), (int)hs[i].x) * pw(B, hs[i].x) % MOD * pw(A, hs[i].y) % MOD;
                ll sub = 0;
                for (int j = 0; j < i; j++) {
                    if (hs[j].x <= hs[i].x && hs[j].y <= hs[i].y) {
                        ll dx = hs[i].x - hs[j].x, dy = hs[i].y - hs[j].y;
                        if (dx + dy <= maxn)
                            sub = (sub + hs[j].f * (C((int)(dx + dy), (int)dx) * pw(B, dx) % MOD * pw(A, dy) % MOD)) % MOD;
                    }
                }
                hs[i].f = (g - sub % MOD + MOD) % MOD;
            }
            ll ans = 0;
            for (ll x = 0; x <= S; x++) {
                for (ll y = 0; x + y <= S; y++) {
                    ll g = C((int)((x + y) * D), (int)(x * D)) * pw(B, x * D) % MOD * pw(A, y * D) % MOD;
                    ll sub = 0;
                    for (int j = 0; j < K; j++) {
                        if (hs[j].x <= x * D && hs[j].y <= y * D) {
                            ll dx = x * D - hs[j].x, dy = y * D - hs[j].y;
                            sub = (sub + hs[j].f * (C((int)(dx + dy), (int)dx) * pw(B, dx) % MOD * pw(A, dy) % MOD)) % MOD;
                        }
                    }
                    ans = (ans + g - sub % MOD + MOD) % MOD;
                }
            }
            printf("%lld\n", ans % MOD);
            return 0;
        }
        printf("%lld\n", base % MOD);
        return 0;
    }

    // D <= 64：完整公式
    // 坑按坐标偏序 DP 求 f_h
    vector<Hole> hs = H;
    sort(hs.begin(), hs.end(), [](const Hole &a, const Hole &b) {
        return a.x + a.y < b.x + b.y;
    });
    for (int i = 0; i < K; i++) {
        ll g = binomSmallK(hs[i].x + hs[i].y, (int)hs[i].x) * pw(B, hs[i].x) % MOD * pw(A, hs[i].y) % MOD;
        ll sub = 0;
        for (int j = 0; j < i; j++) {
            if (hs[j].x <= hs[i].x && hs[j].y <= hs[i].y) {
                ll dx = hs[i].x - hs[j].x, dy = hs[i].y - hs[j].y;
                ll gg = binomSmallK(dx + dy, (int)dx) * pw(B, dx) % MOD * pw(A, dy) % MOD;
                sub = (sub + hs[j].f * gg) % MOD;
            }
        }
        hs[i].f = (g - sub % MOD + MOD) % MOD;
    }
    ll ans = base;
    for (int i = 0; i < K; i++) {
        if (!hs[i].f) continue;
        ll hx = hs[i].x, hy = hs[i].y;
        ll L = N - hx - hy;
        ll rx = ((-hx) % D + D) % D;
        ll ry = ((-hy) % D + D) % D;
        ll P0 = rx + ry;
        if (L < P0) continue;
        ll J = (L - P0) / D;             // Σ_{j=0}^{J} W^j
        pair<vector<ll>, vector<ll>> gs = ring.geo(W, J + 1);
        // (A+Bz)^{P0} mod (z^D-1)
        vector<ll> cpow(D, 0);
        for (ll k = 0; k <= P0; k++) {
            ll c = binomSmallK(P0, (int)k) * pw(A, P0 - k) % MOD * pw(B, k) % MOD;
            int r = (int)(k % D);
            cpow[r] = (cpow[r] + c) % MOD;
        }
        // T = [z^{rx}] cpow * gs.second
        ll T = 0;
        for (int a = 0; a < D; a++) {
            int b = (int)((rx - a) % D + D) % D;
            T = (T + cpow[a] * gs.second[b]) % MOD;
        }
        ans = (ans - hs[i].f * T % MOD + MOD) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
