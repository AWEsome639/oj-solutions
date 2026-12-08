// LOJ-573 「LibreOJ NOI Round #2」单枪匹马
// f(a_l..a_r) = [a_l; a_{l+1}, ..., a_r] = x/y.
// Matrix: M(a) = [[a,1],[1,0]]; product M(a_l)..M(a_r) = [[x,*],[y,*]]
// (continued-fraction convergents are already coprime, so x,y are exactly
//  numerator/denominator entries).  Append + range product -> segment tree.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;
static const int MAXN = 1 << 20;  // >= 1e6

struct Mat {
    int a, b, c, d;  // [[a,b],[c,d]]
};
static inline Mat mul(const Mat &x, const Mat &y) {
    Mat r;
    r.a = (int)(((ll)x.a * y.a + (ll)x.b * y.c) % MOD);
    r.b = (int)(((ll)x.a * y.b + (ll)x.b * y.d) % MOD);
    r.c = (int)(((ll)x.c * y.a + (ll)x.d * y.c) % MOD);
    r.d = (int)(((ll)x.c * y.b + (ll)x.d * y.d) % MOD);
    return r;
}

static Mat seg[2 * MAXN];

int main() {
    int N, M, Type;
    if (scanf("%d %d %d", &N, &M, &Type) != 3) return 0;
    Mat id;
    id.a = id.d = 1;
    id.b = id.c = 0;
    for (int i = 0; i < 2 * MAXN; i++) seg[i] = id;
    int cur = 0;
    for (int i = 1; i <= N; i++) {
        int x;
        scanf("%d", &x);
        Mat m;
        m.a = x;
        m.b = 1;
        m.c = 1;
        m.d = 0;
        seg[MAXN + (cur++)] = m;
    }
    for (int i = MAXN - 1; i >= 1; i--) seg[i] = mul(seg[2 * i], seg[2 * i + 1]);
    int ansx = 0, ansy = 0;
    for (int q = 0; q < M; q++) {
        int opt;
        scanf("%d", &opt);
        if (opt == 1) {
            int x;
            scanf("%d", &x);
            if (Type == 1) x ^= (ansx ^ ansy);
            Mat m;
            m.a = x;
            m.b = 1;
            m.c = 1;
            m.d = 0;
            int p = MAXN + (cur++);
            seg[p] = m;
            for (p >>= 1; p; p >>= 1) seg[p] = mul(seg[2 * p], seg[2 * p + 1]);
        } else {
            int l, r;
            scanf("%d %d", &l, &r);
            if (Type == 1) {
                l ^= (ansx ^ ansy);
                r ^= (ansx ^ ansy);
            }
            // product over [l-1, r) in 0-based
            int L = l - 1 + MAXN, R = r + MAXN;
            Mat lf = id, rt = id;
            while (L < R) {
                if (L & 1) lf = mul(lf, seg[L++]);
                if (R & 1) rt = mul(seg[--R], rt);
                L >>= 1;
                R >>= 1;
            }
            Mat res = mul(lf, rt);
            ansx = res.a;
            ansy = res.c;
            printf("%d %d\n", ansx, ansy);
        }
    }
    return 0;
}
