// UOJ #386 【UNR #3】鸽子固定器
// 选至多 m 个物品, 最大化 (选中的 Σv)^{d_v} - (max s - min s)^{d_s}
//
// 引理: 按 s 升序, 记 W(l,r) = 窗口 [l,r] 内 v 最大的至多 m 个之和, 则
//   OPT = max_{l<=r} [ W(l,r)^{d_v} - (s_r - s_l)^{d_s} ].
//   证: 任一集合 A, 取窗口=[min s, max s] ⇒ W >= Σ_A v 且跨距相同, 故右式 >= OPT;
//       反之对窗口取到 W 的那组集合 B, span(B) <= s_r - s_l, 故右式 <= OPT.
//
// 锚定 (并列安全): 取全序 ≺ = (v 降序, 下标 升序). 对窗口取"按 ≺ 最大的 m 个"得到集合 A,
//   A 的 v 和恰为 W (并列者 v 相同), 故 A 仍是候选最优. 令 i = A 中 ≺ 最小者.
//   关键: 此时任何已插入(≻ i)且落在 A 的紧凑窗口内的元素必属于 A ——
//   否则它 v >= v_i, 若 v > v_i 或 (v == v_i 且下标 < i) 都推出它 ≻ i 从而必须入选 A, 矛盾.
//   ⇒ A\{i} 正是 i 左右两侧"最近的" j 个 + (m-1-j) 个, j = A 中在 i 左侧的个数.
//   于是锚定 i, 枚举 j = 0..m-1 即可, 无需任何"v 最小者唯一"假设.
//   每个候选集合都用它自己的真实跨距求值 ⇒ 不会高估.
//
// |A| < m 的情况: 窗口长度 <= m 时整窗全取, O(n*m) 直接枚举.
// 复杂度 O(n*m) (每锚点 O(m) 次链表/集合游走) + O(n*m) 整窗枚举.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <set>

typedef long long ll;
typedef __int128 lll;

static int n;
static ll M;
static int DS, DV;
static std::vector<ll> S, V;
static lll best;

static inline lll ipow(ll x, int e) {
    if (e <= 0) return 1;
    if (e == 1) return (lll)x;
    return (lll)x * (lll)x;
}
static inline void upd(ll sum, ll span) {
    lll val = ipow(sum, DV) - ipow(span, DS);
    if (val > best) best = val;
}
static void printLLL(lll x) {
    if (x == 0) { putchar('0'); putchar('\n'); return; }
    if (x < 0) { putchar('-'); x = -x; }
    char buf[64]; int len = 0;
    while (x > 0) { buf[len++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (len > 0) putchar(buf[--len]);
    putchar('\n');
}

int main() {
    if (scanf("%d %lld %d %d", &n, &M, &DS, &DV) != 4) return 0;
    std::vector<std::pair<ll, ll> > a(n);
    for (int i = 0; i < n; i++) {
        ll s, v;
        if (scanf("%lld %lld", &s, &v) != 2) return 0;
        a[i] = std::make_pair(s, v);
    }
    if (n <= 0) { printf("0\n"); return 0; }
    std::sort(a.begin(), a.end());
    S.resize(n); V.resize(n);
    for (int i = 0; i < n; i++) { S[i] = a[i].first; V[i] = a[i].second; }

    ll m = M;
    if (m > (ll)n) m = (ll)n;
    if (m < 1) m = 1;

    best = -(((lll)1) << 126);

    // ---- 情况 1: |A| <= m, 窗口长度 <= m 时整窗全取 ----
    for (int l = 0; l < n; l++) {
        ll sum = 0, sl = S[l];
        int rmax = (int)std::min<ll>((ll)n - 1, (ll)l + m - 1);
        for (int r = l; r <= rmax; r++) { sum += V[r]; upd(sum, S[r] - sl); }
    }

    // ---- 情况 2: |A| = m, 按 ≺ = (v 降序, 下标升序) 逐个插入并锚定 ----
    if (m >= 2) {
        std::vector<int> ord(n);
        for (int i = 0; i < n; i++) ord[i] = i;
        std::sort(ord.begin(), ord.end(), [](int x, int y) {
            if (V[x] != V[y]) return V[x] > V[y];
            return x < y;
        });
        int need = (int)(m - 1);
        std::set<int> st;                    // 已插入元素的下标集合 (按 s 有序)
        std::vector<int> Lp(need + 1), Rp(need + 1);
        std::vector<ll> pl(need + 1), pr(need + 1);
        for (int oi = 0; oi < n; oi++) {
            int pos = ord[oi];
            int nl = 0, nr = 0;
            std::set<int>::iterator it = st.lower_bound(pos);
            {
                std::set<int>::iterator jt = it;
                while (nl < need && jt != st.begin()) { --jt; Lp[nl++] = *jt; }
            }
            {
                std::set<int>::iterator jt = it;
                while (nr < need && jt != st.end()) { Rp[nr++] = *jt; ++jt; }
            }
            pl[0] = 0;
            for (int i = 0; i < nl; i++) pl[i + 1] = pl[i] + V[Lp[i]];
            pr[0] = 0;
            for (int i = 0; i < nr; i++) pr[i + 1] = pr[i] + V[Rp[i]];
            for (int j = 0; j <= need; j++) {
                int k = need - j;
                if (j <= nl && k <= nr) {
                    ll sum = V[pos] + pl[j] + pr[k];
                    int le = (j > 0) ? Lp[j - 1] : pos;
                    int ri = (k > 0) ? Rp[k - 1] : pos;
                    upd(sum, S[ri] - S[le]);
                }
            }
            st.insert(pos);
        }
    }

    printLLL(best);
    return 0;
}
