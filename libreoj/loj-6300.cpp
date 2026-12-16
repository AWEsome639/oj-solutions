#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 1000000007;

static int fact[250005], invFact[250005];

struct Query { int y, x, id; unsigned long long ord; };

static inline unsigned long long hilbertOrder(int x, int y, int pow, int rot) {
    if (pow == 0) return 0;
    int hpow = 1 << (pow - 1);
    int seg = (x < hpow) ? ((y < hpow) ? 0 : 3) : ((y < hpow) ? 1 : 2);
    seg = (seg + rot) & 3;
    static const int rotateDelta[4] = {3, 0, 0, 1};
    int nx = x & (x ^ hpow), ny = y & (y ^ hpow);
    int nrot = (rot + rotateDelta[seg]) & 3;
    unsigned long long subSquareSize = 1ULL << (2 * pow - 2);
    unsigned long long ans = (unsigned long long)seg * subSquareSize;
    unsigned long long add = hilbertOrder(nx, ny, pow - 1, nrot);
    ans += (seg == 1 || seg == 2) ? add : (subSquareSize - add - 1);
    return ans;
}

int main() {
    int T; long long P;
    if (scanf("%d %lld", &T, &P) != 2) return 0;
    vector<int> Ns(T), Ms(T), ans(T);
    int maxY = 0;
    for (int i = 0; i < T; i++) {
        scanf("%d %d", &Ns[i], &Ms[i]);
        int y = Ns[i] + Ms[i];
        if (y > maxY) maxY = y;
    }
    fact[0] = 1;
    for (int i = 1; i <= maxY; i++) fact[i] = (ll)fact[i - 1] * i % MOD;
    invFact[maxY] = 1;
    {
        ll a = fact[maxY], e = MOD - 2, r = 1;
        while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
        invFact[maxY] = (int)r;
    }
    for (int i = maxY; i >= 1; i--) invFact[i - 1] = (ll)invFact[i] * i % MOD;

    vector<Query> qs;
    qs.reserve(T);
    for (int i = 0; i < T; i++) {
        int N = Ns[i], M = Ms[i];
        int y = N + M;
        int mn = N < M ? N : M;
        int x = mn - 1;
        if (x < 0) {
            int base = N - M; if (base < 0) base = 0;
            ans[i] = base;
            continue;
        }
        Query q; q.y = y; q.x = x; q.id = i;
        int pw = 1; while ((1 << pw) <= maxY) pw++;
        q.ord = hilbertOrder(y, x, pw, 0);
        qs.push_back(q);
    }
    sort(qs.begin(), qs.end(), [](const Query &a, const Query &b) { return a.ord < b.ord; });

    int cy = 0, cx = 0;
    uint32_t S = 1;    // sum_{i=0}^{cx} C(cy,i)
    const uint64_t M = MOD;
    for (size_t qi = 0; qi < qs.size(); qi++) {
        int ty = qs[qi].y, tx = qs[qi].x;
        while (cy < ty) {
            uint32_t term = (uint32_t)((uint64_t)fact[cy] * invFact[cx] % M * invFact[cy - cx] % M);
            uint32_t v = S << 1;
            int64_t d = (int64_t)v - (int64_t)term;
            if (d < 0) d += MOD; else if (d >= MOD) d -= MOD;
            S = (uint32_t)d;
            ++cy;
        }
        while (cx > tx) {
            uint32_t term = (uint32_t)((uint64_t)fact[cy] * invFact[cx] % M * invFact[cy - cx] % M);
            if (S < term) S += MOD;
            S -= term;
            --cx;
        }
        while (cy > ty) {
            uint32_t term = (uint32_t)((uint64_t)fact[cy - 1] * invFact[cx] % M * invFact[cy - 1 - cx] % M);
            uint32_t sm = S + term; if (sm >= MOD) sm -= MOD;
            if (sm & 1) sm += MOD;
            S = sm >> 1;
            --cy;
        }
        while (cx < tx) {
            ++cx;
            uint32_t term = (uint32_t)((uint64_t)fact[cy] * invFact[cx] % M * invFact[cy - cx] % M);
            S += term; if (S >= MOD) S -= MOD;
        }
        int i = qs[qi].id;
        int N = Ns[i], M = Ms[i];
        int invC = (ll)invFact[N + M] * fact[N] % MOD * fact[M] % MOD;
        int val = (ll)S * invC % MOD;
        int base = N > M ? N - M : 0;
        val += base; if (val >= MOD) val -= MOD;
        ans[i] = val;
    }
    string out; out.reserve(T * 12);
    for (int i = 0; i < T; i++) {
        out += to_string(ans[i]); out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
