// UOJ #723 【JOISC2022】京都观光
// 模型: 路径由每个层界(第 l 条东西街)的跨越列 s_2<=...<=s_H 刻画,
//   代价 = (W-1)A_1 + sum_{l=2..H} [ (A_l-A_{l-1})(W-s_l) + B_{s_l} ]
// 即"层->列"的单调(保序)分配: 每层代价 g_l(s)=c_l(W-s)+B_s, s 非降.
// 相邻不满足单调的块合并(PAVA)；块代价 C(W-s)+m*B_s, C=A_b-A_{a-1}, m=块长.
// 块最优 s = 直线族 {B_s - x s} 在 x=C/m 处的取值点 => 点集 (s,B_s) 的下凸壳上二分.
// 已用 3 个独立真值器 + 10 万随机/对抗小例对拍 (见 uoj-723.md).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <cassert>
using namespace std;
typedef long long ll;
typedef __int128 lll;

static int H, W;
static vector<ll> A, B;   // 1-indexed
static vector<int> hullp; // lower convex hull of points (s, B[s]), s ascending

// turn of (s1,s2,s3): >0 left(strictly convex downward chain kept), <=0 pop
static int turn(int s1, int s2, int s3) {
    lll ax = s2 - s1, ay = (lll)B[s2] - B[s1];
    lll bx = s3 - s2, by = (lll)B[s3] - B[s2];
    lll c = ax * by - ay * bx;
    return c > 0 ? 1 : (c < 0 ? -1 : 0);
}
static inline lll blockVal(ll C, ll m, int s) { return (lll)C * (ll) (W - s) + (lll)m * B[s]; }
// argmin over s of C*(W-s)+m*B[s]  (m>0) -> unimodal along lower hull
static int query(ll C, ll m) {
    int lo = 0, hi = (int)hullp.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (blockVal(C, m, hullp[mid]) <= blockVal(C, m, hullp[mid + 1])) hi = mid;
        else lo = mid + 1;
    }
    return hullp[lo];
}

int main() {
    if (scanf("%d %d", &H, &W) != 2) return 0;
    if (!(H >= 2 && H <= 100000 && W >= 2 && W <= 100000)) { fprintf(stderr, "bad HW\n"); abort(); }
    A.assign(H + 1, 0); B.assign(W + 1, 0);
    for (int i = 1; i <= H; i++) { if (scanf("%lld", &A[i]) != 1) return 0; if (!(A[i] >= 1 && A[i] <= 1000000000LL)) { fprintf(stderr, "bad A\n"); abort(); } }
    for (int j = 1; j <= W; j++) { if (scanf("%lld", &B[j]) != 1) return 0; if (!(B[j] >= 1 && B[j] <= 1000000000LL)) { fprintf(stderr, "bad B\n"); abort(); } }
    // build lower hull of (s, B[s])
    hullp.reserve(W);
    for (int s = 1; s <= W; s++) {
        while (hullp.size() >= 2 && turn(hullp[hullp.size() - 2], hullp.back(), s) <= 0) hullp.pop_back();
        hullp.push_back(s);
    }
    // PAVA over levels l=2..H
    struct Blk { ll C, m; int s; lll v; };
    vector<Blk> st; st.reserve(H);
    lll sum = 0;
    for (int l = 2; l <= H; l++) {
        ll C = A[l] - A[l - 1], m = 1;
        int s = query(C, m);
        while (!st.empty() && st.back().s > s) {
            C += st.back().C; m += st.back().m; st.pop_back();
            s = query(C, m);
        }
        lll v = blockVal(C, m, s);
        st.push_back({C, m, s, v});
    }
    for (size_t i = 0; i < st.size(); i++) sum += st[i].v;
    lll ans = (lll)(W - 1) * A[1] + sum;
    // 规模自检: 任意合法路径代价 <= (W-1)*maxA + (H-1)*maxB
    assert(ans >= 0 && ans <= (lll)(W - 1) * 1000000000LL + (lll)(H - 1) * 1000000000LL);
    // print __int128
    char buf[64]; int n = 0;
    if (ans == 0) buf[n++] = '0';
    while (ans > 0) { buf[n++] = char('0' + (int)(ans % 10)); ans /= 10; }
    for (int i = n - 1; i >= 0; i--) putchar(buf[i]);
    putchar('\n');
    return 0;
}
