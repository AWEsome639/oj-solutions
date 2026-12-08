// UOJ #402 【CTSC2018】混合果汁
// 传统题：读 stdin，写 stdout。
// 做法：把果汁按美味度 d 降序排序，前缀 k 即“所有 d >= d_k 的果汁”。
//      对每个前缀建可持久化权值线段树（价格维），维护 (升数, 费用)。
//      判定前缀 k 可行 <=> 总升数 >= L 且 用 k 内最便宜的 L 升的最小费用 <= g。
//      可行性随 k 单调（k 越大可选果汁越多，最便宜 L 升的费用不增），
//      故每次询问二分出“最小的可行 k”，答案即 d_k；若 k = n 都不可行输出 -1。
#include <cstdio>
#include <algorithm>
#include <vector>

typedef long long ll;

static const int MAXN = 100005;
static const int MAXNODE = MAXN * 20;

struct Juice {
    int d, p, l;
};

static Juice a[MAXN];
static int pr[MAXN];          // 离散化后的价格（升序）
static int rt[MAXN];          // rt[k] = 前 k 种果汁对应的版本根

static int lc[MAXNODE], rc[MAXNODE];
static ll sL[MAXNODE], sC[MAXNODE];   // 升数之和、费用之和
static int tot = 0;

static int upd(int pre, int l, int r, int pos, ll addL, ll addC) {
    int cur = ++tot;
    lc[cur] = lc[pre];
    rc[cur] = rc[pre];
    sL[cur] = sL[pre] + addL;
    sC[cur] = sC[pre] + addC;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = upd(lc[pre], l, mid, pos, addL, addC);
    else rc[cur] = upd(rc[pre], mid + 1, r, pos, addL, addC);
    return cur;
}

// 在版本 u 中买 need 升（保证该版本总升数 >= need），返回最小费用
static ll minCost(int u, int l, int r, ll need) {
    if (need <= 0) return 0;
    if (u == 0) return (ll)4e18;         // 兜底：该版本里没有这些升数
    if (l == r) return need * (ll)pr[l];
    int mid = (l + r) >> 1;
    int L = lc[u];
    if (sL[L] >= need) return minCost(L, l, mid, need);
    return sC[L] + minCost(rc[u], mid + 1, r, need - sL[L]);
}

static bool cmpD(const Juice &x, const Juice &y) {
    return x.d > y.d;
}

static char ibuf[1 << 23];
static int ipos = 0, ilen = 0;

static int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static bool readInt(ll &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    ll v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    out = v;
    return true;
}

int main() {
    ll n0 = 0, m0 = 0;
    if (!readInt(n0)) return 0;
    readInt(m0);
    int n = (int)n0, m = (int)m0;

    std::vector<int> ps;
    ps.reserve(n);
    for (int i = 0; i < n; i++) {
        ll d, p, l;
        readInt(d); readInt(p); readInt(l);
        a[i].d = (int)d;
        a[i].p = (int)p;
        a[i].l = (int)l;
        ps.push_back((int)p);
    }
    std::sort(ps.begin(), ps.end());
    ps.erase(std::unique(ps.begin(), ps.end()), ps.end());
    int pc = (int)ps.size();
    for (int i = 0; i < pc; i++) pr[i + 1] = ps[i];

    std::sort(a, a + n, cmpD);

    rt[0] = 0;
    for (int i = 1; i <= n; i++) {
        int pos = (int)(std::lower_bound(ps.begin(), ps.end(), a[i - 1].p) - ps.begin()) + 1;
        rt[i] = upd(rt[i - 1], 1, pc, pos, (ll)a[i - 1].l, (ll)a[i - 1].p * (ll)a[i - 1].l);
    }

    for (int q = 0; q < m; q++) {
        ll g = 0, L = 0;
        readInt(g); readInt(L);
        int lo = 1, hi = n, ans = -1;
        if (sL[rt[n]] >= L && minCost(rt[n], 1, pc, L) <= g) {
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (sL[rt[mid]] >= L && minCost(rt[mid], 1, pc, L) <= g) hi = mid;
                else lo = mid + 1;
            }
            ans = a[lo - 1].d;
        }
        printf("%d\n", ans);
    }
    return 0;
}
