// UOJ #621 【JOISC2021】最差记者 4 / worst reporter 4
// 前缀质量形式：非环点只做「删 min(c,D) ／ 插 (h,c) ／ base += min(c,D)」三步；环点只合并子结构并枚举候选。
#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 200005;      // n <= 2e5
static const int MAXT = 4200005;     // 动态开点池上界 n*(log2(m)+1) = 2e5*19

int n, m;                            // m = 不同 H 的个数，坐标 0..m-1
int A[MAXN];                         // 出边（i 报给 A[i]）
int C[MAXN], hi[MAXN], sb[MAXN];     // sb: 离散化缓冲
int rt[MAXN];                        // 每点当前的前缀质量线段树根
int dg[MAXN], qu[MAXN], vis[MAXN], cy[MAXN];
ll  ac[MAXN];                        // 每点累积的 base (A_u)
ll  pp[MAXN];                        // 环上 (hi,C) 打包：hi<<32 | C
int ls[MAXT], rs[MAXT];
ll  sm[MAXT];
int tp;
long long oU, oC, oM, oP;            // op 计数（upd/cut/merge/prefix）

static inline int newNode() { int x = ++tp; ls[x] = rs[x] = 0; sm[x] = 0; return x; }

int merge(int a, int b) {             // 线段树合并（同一坐标质量相加）
    ++oM;
    if (!a || !b) return a | b;
    sm[a] += sm[b];
    ls[a] = merge(ls[a], ls[b]);
    rs[a] = merge(rs[a], rs[b]);
    return a;
}
void add(int &p, int l, int r, int pos, ll v) {          // 单点加
    ++oU;
    if (!p) p = newNode();
    sm[p] += v;
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (pos <= mid) add(ls[p], l, mid, pos, v);
    else            add(rs[p], mid + 1, r, pos, v);
}
ll prefix(int p, int l, int r, int pos) {                // 坐标严格 < pos 的质量和
    ++oP;
    if (!p || pos <= l) return 0;
    if (r < pos) return sm[p];
    int mid = (l + r) >> 1;
    ll s = prefix(ls[p], l, mid, pos);
    if (pos > mid + 1) s += prefix(rs[p], mid + 1, r, pos);
    return s;
}
ll cut(int p, int l, int r, int pos, ll k) {              // 从坐标 < pos 里「由大到小」删至多 k 的质量，返回实删
    ++oC;
    if (!p || k <= 0 || pos <= l) return 0;
    if (r < pos && sm[p] <= k) { ll t = sm[p]; sm[p] = 0; ls[p] = rs[p] = 0; return t; }
    if (l == r) { ll t = sm[p] < k ? sm[p] : k; sm[p] -= t; return t; }
    int mid = (l + r) >> 1;
    ll g = cut(rs[p], mid + 1, r, pos, k);
    if (g < k) g += cut(ls[p], l, mid, pos, k - g);
    sm[p] -= g;
    return g;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        if (scanf("%d %d %d", &A[i], &sb[i], &C[i]) != 3) return 0;
        ++dg[A[i]];                                      // dg = 未处理儿子数
    }
    for (int i = 1; i <= n; i++) hi[i] = sb[i];
    sort(sb + 1, sb + n + 1);
    m = (int)(unique(sb + 1, sb + n + 1) - sb - 1);
    for (int i = 1; i <= n; i++)
        hi[i] = (int)(lower_bound(sb + 1, sb + m + 1, hi[i]) - sb) - 1;

    int qh = 0, qt = 0;
    for (int i = 1; i <= n; i++) if (!dg[i]) qu[qt++] = i;

    while (qh < qt) {                                    // 剥序：儿子先于父亲
        int u = qu[qh++];
        ll D = prefix(rt[u], 0, m - 1, hi[u]);           // 严格低于 h_u 的质量
        ll k = (ll)C[u] < D ? C[u] : D;
        if (k > 0) cut(rt[u], 0, m - 1, hi[u], k);       // 从低于 h_u 的最大位置往小删 k
        add(rt[u], 0, m - 1, hi[u], C[u]);               // 插入点 (h_u, c_u)
        ac[u] += k;                                      // base 只加 min(c_u, D)
        int p = A[u];                                    // 并入父亲；环点只并入、永不出队
        ac[p] += ac[u];
        rt[p] = merge(rt[p], rt[u]);
        if (--dg[p] == 0) qu[qt++] = p;
    }

    ll ans = 0;
    for (int s = 1; s <= n; s++) {
        if (!dg[s] || vis[s]) continue;                  // dg > 0 ⇔ 环点
        int c = 0;
        for (int u = s; !vis[u]; u = A[u]) { vis[u] = 1; cy[c++] = u; }
        ll base = 0, csum = 0, best;
        int r = 0;
        for (int i = 0; i < c; i++) {
            int u = cy[i];
            base += ac[u]; csum += C[u];                 // 环点自身不做三步，只收子结构的 base
            r = merge(r, rt[u]);
            pp[i] = ((ll)hi[u] << 32) | (unsigned)C[u];
        }
        best = base + csum;                             // 候选 j = 0（最小坐标，0-based）
        sort(pp, pp + c);
        for (int i = 0; i < c; ) {                      // 其余候选 j = h_c，按 h 聚合 bonus
            int j = i, hv = (int)(pp[i] >> 32);
            ll bs = 0;
            while (j < c && (int)(pp[j] >> 32) == hv) { bs += (ll)(unsigned)(pp[j] & 0xffffffffu); ++j; }
            ll v = base + prefix(r, 0, m - 1, hv) + csum - bs;
            if (v < best) best = v;
            i = j;
        }
        ans += best;
    }
    printf("%lld\n", ans);
#ifdef OPCNT
    fprintf(stderr, "ops upd=%lld cut=%lld merge=%lld prefix=%lld pool=%d/%d\n", oU, oC, oM, oP, tp, MAXT);
#endif
    return 0;
}
