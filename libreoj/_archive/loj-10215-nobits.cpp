#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
#include <iostream>
typedef long long ll;
static ll mygcd(ll a, ll b){ while(b){ ll t=a%b; a=b; b=t; } return a<0?-a:a; }
// 枚举山洞数 M (从 max C_i 到 1e6)，判定任意两人在寿命内是否会同洞：
//   (C_i + P_i t) ≡ (C_j + P_j t) (mod M)
//   => (P_i - P_j) t ≡ C_j - C_i (mod M)
// 扩展欧几里得求最小非负解 t0; 若 t0 <= min(L_i, L_j) 该 M 不合法。
// 优化: 只保留 min(L_i,L_j) > 0 的对并按 minL 降序 (更容易早冲突);
//       minL >= M-1 时不必求逆元, 只需 gcd 可解性判定。
#include <cstdio>
#include <algorithm>
#include <numeric>

typedef long long ll;

static int N;
static int C[16], P[16], L[16];

struct Pair {
    int minL;
    int a;   // P_i - P_j (可能为负)
    int b;   // C_j - C_i
    int aa;  // |a|
};

static Pair prs[128];
static int prn = 0;
static bool dupC = false;

static ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll g = extgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}

static bool cmpPair(const Pair &x, const Pair &y) { return x.minL > y.minL; }

static bool check(ll M) {
    for (int k = 0; k < prn; ++k) {
        const Pair &q = prs[k];
        if ((ll)q.minL < M - 1) {
            ll g = mygcd((ll)q.aa, M);
            if ((ll)q.b % g != 0) continue;
            ll am = q.a / g, bm = q.b / g, mm = M / g;
            if (mm == 1) return false;          // 所有 t 都是解, t=0 即同洞
            ll t0 = ((bm % mm) + mm) % mm;
            ll x2, y2;
            extgcd(((am % mm) + mm) % mm, mm, x2, y2);
            x2 = ((x2 % mm) + mm) % mm;
            t0 = (ll)((__int128)t0 * x2 % mm);
            if (t0 <= q.minL) return false;
        } else {
            // minL >= M-1 >= t0 (t0 < mm <= M), 只要可解就必冲突
            if ((ll)q.b % mygcd((ll)q.aa, M) == 0) return false;
        }
    }
    if (dupC) return false;                     // 初始即同洞
    return true;
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    int lo = 1;
    for (int i = 0; i < N; ++i) {
        scanf("%d %d %d", &C[i], &P[i], &L[i]);
        if (C[i] > lo) lo = C[i];
    }
    for (int i = 0; i < N; ++i)
        for (int j = i + 1; j < N; ++j) {
            int ml = L[i] < L[j] ? L[i] : L[j];
            if (C[i] == C[j]) dupC = true;       // 同洞起步, t=0 冲突
            if (ml <= 0) continue;               // t=0 之外不会再相遇于寿命内
            Pair q;
            q.minL = ml;
            q.a = P[i] - P[j];
            q.b = C[j] - C[i];
            q.aa = q.a < 0 ? -q.a : q.a;
            prs[prn++] = q;
        }
    std::sort(prs, prs + prn, cmpPair);
    for (ll M = lo; M <= 1000000; ++M)
        if (check(M)) { printf("%lld\n", M); return 0; }
    return 0;
}
