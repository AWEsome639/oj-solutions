// UOJ #386 【UNR #3】鸽子固定器
// 选至多 m 个物品, 最大化 (Σv)^{d_v} - (max s - min s)^{d_s}
//
// 引理: 按 s 升序. 记 W(l,r)=窗口内 v 最大的至多 m 个之和, 则
//   OPT = max_{l<=r} [ W(l,r)^{d_v} - (s_r - s_l)^{d_s} ]
//   (→: 该堆自身跨距 <= 窗口跨距; ←: 取最优集合的 [min,max] 窗口, 其 top-m 和 >= 集合 v 和)
// 且峰点可令 l,r 都在 top-m 内, 于是若最优集合 A 大小 = m, 令 i = A 的 v 最小者:
//   A = {i} ∪ (窗口内 v 比 i 大的物品), 窗口两端是这些次者的连续段两端.
//   只有三种形态: i 最左 / i 最右 / i 在内部 => 每个 i 仅 O(m) 个候选窗口.
//   相等 v 用两条互补全序 (下标升/降) 各跑一遍, 保证并列时两端都能取到最内.
// |A| < m <=> 窗口长度 <= m-1, 直接枚举.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
typedef long long ll;

static int n;
static ll M;
static int DS, DV;
static std::vector<ll> S, V, PV;
static ll ans = 0;

static inline ll pw(ll x, int e) { return e == 1 ? x : x * x; }
static inline void upd(ll sum, ll span) {
    ll val = pw(sum, DV) - pw(span, DS);
    if (val > ans) ans = val;
}

static int fsqrt;
static std::vector<int> tcnt, prv, nxt;

static inline void addC(int i) { for (; i <= n; i += i & -i) tcnt[i]++; }
static inline int sumC(int i) { int r = 0; for (; i > 0; i -= i & -i) r += tcnt[i]; return r; }
static inline int kth(int k) {
    int pos = 0;
    for (int p = fsqrt; p; p >>= 1)
        if (pos + p <= n && tcnt[pos + p] < k) { pos += p; k -= tcnt[pos]; }
    return pos;  // 1-based index
}

static void solveOrder(const std::vector<int>& ord, ll need) {
    tcnt.assign(n + 1, 0);
    prv.assign(n, -1); nxt.assign(n, -1);
    int K = 0;
    for (size_t oi = 0; oi < ord.size(); oi++) {
        int pos = ord[oi];
        int rank = sumC(pos);  // pos 是 1-based -> 严格左侧个数
        int L = (rank == 0) ? -1 : (kth(rank) - 1);
        int R = (rank == K) ? -1 : (kth(rank + 1) - 1);
        // ① i 最左端: 右侧最近 need 个
        if ((ll)(K - rank) >= need) {
            ll sum = 0; int last = -1, cur = R;
            for (ll k = 0; k < need; k++) { sum += V[cur]; last = cur; cur = nxt[cur]; }
            upd(sum + V[pos], S[last] - S[pos]);
        }
        // ② i 最右端: 左侧最近 need 个
        if ((ll)rank >= need) {
            ll sum = 0; int last = -1, cur = L;
            for (ll k = 0; k < need; k++) { sum += V[cur]; last = cur; cur = prv[cur]; }
            upd(sum + V[pos], S[pos] - S[last]);
        }
        // ③ i 在内部: 连续段 [left,right] 长 need, 且 left<pos<right
        if (need >= 2 && rank >= 1 && (ll)(K - rank) >= 1) {
            int left = L, right = L;
            ll sum = V[left];
            bool ok = true;
            for (ll k = 1; k < need; k++) {
                right = nxt[right];
                if (right == -1) { ok = false; break; }
                sum += V[right];
            }
            while (ok) {
                if (right <= pos) break;   // 段右端必须严格在 pos 右侧
                upd(sum + V[pos], S[right] - S[left]);
                int nl = prv[left];
                int nr = prv[right];
                if (nl == -1 || nr < 0 || nr <= pos) break;
                sum += V[nl] - V[right];
                left = nl; right = nr;
            }
        }
        // 插入 pos 到下标有序链表
        prv[pos] = L; nxt[pos] = R;
        if (L != -1) nxt[L] = pos;
        if (R != -1) prv[R] = pos;
        addC(pos + 1); K++;
    }
}

int main() {
    if (scanf("%d %lld %d %d", &n, &M, &DS, &DV) != 4) return 0;
    std::vector<std::pair<ll, ll> > a(n);
    for (int i = 0; i < n; i++) {
        ll s, v;
        if (scanf("%lld %lld", &s, &v) != 2) return 0;
        a[i] = std::make_pair(s, v);
    }
    std::sort(a.begin(), a.end());
    S.resize(n); V.resize(n); PV.assign(n + 1, 0);
    for (int i = 0; i < n; i++) { S[i] = a[i].first; V[i] = a[i].second; PV[i + 1] = PV[i] + V[i]; }

    ll m = M; if (m > n) m = n;

    // 情况 1: |A| < m (窗口长度 <= m-1 全取)
    for (int l = 0; l < n; l++) {
        int rmax = (int)std::min<ll>(n - 1, (ll)l + m - 1);
        for (int r = l; r <= rmax; r++) upd(PV[r + 1] - PV[l], S[r] - S[l]);
    }
    if (m >= 2 && n >= 2) {
        fsqrt = 1; while ((fsqrt << 1) <= n) fsqrt <<= 1;
        ll need = m - 1;
        std::vector<int> ord(n);
        for (int i = 0; i < n; i++) ord[i] = i;
        // 顺序 A: v 降序, 同 v 下标升序
        std::sort(ord.begin(), ord.end(), [](int x, int y) {
            if (V[x] != V[y]) return V[x] > V[y];
            return x < y;
        });
        solveOrder(ord, need);
        // 顺序 B: v 降序, 同 v 下标降序
        std::sort(ord.begin(), ord.end(), [](int x, int y) {
            if (V[x] != V[y]) return V[x] > V[y];
            return x > y;
        });
        solveOrder(ord, need);
    }
    printf("%lld\n", ans);
    return 0;
}
