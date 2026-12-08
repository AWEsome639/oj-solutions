// UOJ #839 龙门题字 —— 诊断版：状态数计数 + abort()，杜绝「静默丢状态」
// 说明：模型与 uoj-839.cpp 相同（逐位贪心 + 阻塞者/ban 状态集合），唯一改动是
//   (1) 状态数超过 U839_STATECAP 立刻 abort()（不再静默截断），
//   (2) 加入数据范围 assert（越界会当场炸，不产生 UB 错答案）。
// 本文件不是已验证的提交解，见 uoj-839b.md。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <cassert>
using namespace std;

#ifndef U839_STATECAP
#define U839_STATECAP 5000            /* 上一轮是 400，且是静默截断 */
#endif

static const int MAXN = 200005;        /* max(n, m) */
static const int MAXL = 2000006;       /* L = Σ(r-l+1) <= 2e6 */
static const long long STATECAP = U839_STATECAP;

int n, m;
int a[MAXN];
int ol[MAXN], orr[MAXN], off_[MAXN];   /* op l, r, offset into xtab */
int xtab[MAXL];
int chead[MAXN], cnxt[MAXL], cval[MAXL]; int ctot = 0;
static inline void addCover(int j, int op) {
    assert(ctot < MAXL);
    cnxt[ctot] = chead[j]; cval[ctot] = op; chead[j] = ctot; ++ctot;
}

struct State { vector<int> be, op, ban; };
static bool eqState(const State &A, const State &B) {
    if (A.be.size() != B.be.size()) return false;
    for (size_t i = 0; i < A.be.size(); ++i)
        if (A.be[i] != B.be[i] || A.op[i] != B.op[i]) return false;
    return true;
}
/* 状态数越界：立刻崩，绝不静默截断 */
static inline void bomb(const char *why, int j, long long cnt) {
    fprintf(stderr, "FATAL: %s at position %d (states=%lld > STATECAP=%lld) — "
                    "model needs more states, refusing to truncate\n", why, j, cnt, STATECAP);
    fflush(stderr);
    abort();
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    assert(1 <= n && n <= MAXN - 5);
    assert(0 <= m && m <= MAXN - 5);
    for (int i = 1; i <= n; ++i) { scanf("%d", &a[i]); assert(0 <= a[i] && a[i] <= 1000000000); }
    for (int i = 1; i <= n; ++i) chead[i] = -1;
    int xp = 0;
    for (int i = 0; i < m; ++i) {
        int l, r; if (scanf("%d %d", &l, &r) != 2) return 0;
        assert(1 <= l && l <= r && r <= n);
        assert(xp + (r - l + 1) <= MAXL);
        ol[i] = l; orr[i] = r; off_[i] = xp;
        for (int k = 0; k < r - l + 1; ++k) { scanf("%d", &xtab[xp + k]); assert(0 <= xtab[xp + k] && xtab[xp + k] <= 1000000000); }
        xp += r - l + 1;
        for (int j = l; j <= r; ++j) addCover(j, i);
    }
    vector<State> st; st.push_back(State());
    vector<int> ans(n + 1, 0);
    vector<State> nxt;
    long long peak = 0;
    for (int j = 1; j <= n; ++j) {
        int best = -1; nxt.clear();
        for (size_t si = 0; si < st.size(); ++si) {
            State &s = st[si];
            /* 剪掉 r<j 的阻塞者 */
            int k = 0;
            for (size_t t = 0; t < s.be.size(); ++t)
                if (orr[s.op[t]] >= j) { s.be[k] = s.be[t]; s.op[k] = s.op[t]; ++k; }
            s.be.resize(k); s.op.resize(k);
            /* 选原值 a[j]：必须没有阻塞者，且永久 ban 掉所有覆盖 j 的修改 */
            if (k == 0) {
                State ns = s;
                for (int e = chead[j]; e != -1; e = cnxt[e]) ns.ban.push_back(cval[e]);
                sort(ns.ban.begin(), ns.ban.end());
                ns.ban.erase(unique(ns.ban.begin(), ns.ban.end()), ns.ban.end());
                if (a[j] > best) { best = a[j]; nxt.clear(); nxt.push_back(ns); }
                else if (a[j] == best) {
                    if ((long long)nxt.size() + 1 > STATECAP) bomb("state cap (orig-value branch)", j, (long long)nxt.size() + 1);
                    nxt.push_back(ns);
                }
            }
            for (int e = chead[j]; e != -1; e = cnxt[e]) {
                int q = cval[e];
                if (!s.ban.empty() && binary_search(s.ban.begin(), s.ban.end(), q)) continue;
                int mx = 0;
                for (int t = k - 1; t >= 0; --t) if (s.op[t] != q) { mx = s.be[t]; break; }
                if (ol[q] <= mx) continue;
                int v = xtab[off_[q] + (j - ol[q])];
                State ns = s;
                if (k > 0 && ns.op[k-1] == q) ns.be[k-1] = j;
                else { ns.be.push_back(j); ns.op.push_back(q); }
                if (v > best) { best = v; nxt.clear(); nxt.push_back(ns); }
                else if (v == best) {
                    bool dup = false;
                    for (size_t t = 0; t < nxt.size(); ++t)
                        if (eqState(nxt[t], ns) && nxt[t].ban == ns.ban) { dup = true; break; }
                    if (!dup) {
                        if ((long long)nxt.size() + 1 > STATECAP) bomb("state cap (op branch)", j, (long long)nxt.size() + 1);
                        nxt.push_back(ns);
                    }
                }
            }
        }
        if ((long long)nxt.size() > peak) peak = (long long)nxt.size();
        ans[j] = best;
        st.swap(nxt);
        if (st.empty()) { for (int t = j + 1; t <= n; ++t) ans[t] = a[t]; break; }
    }
    fprintf(stderr, "OK peak_states=%lld cap=%lld\n", peak, STATECAP);
    for (int i = 1; i <= n; ++i) printf("%d%c", ans[i], i == n ? '\n' : ' ');
    return 0;
}
