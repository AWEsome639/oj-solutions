// UOJ #126 【NOI2013】快餐店
// 基环树 1-中心：answer = min( 环上最优, 各棵树内部最优 )
// 标准 IO（附件只有样例数据，无 .h + grader.cpp），故必须有 main。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;
typedef long long ll;
static const ll LLNEG = -(ll)4e18;

int n;
vector<int> head;
struct Edge { int to, nxt; ll len; };
vector<Edge> es;

static inline void addEdge(int u, int v, ll w) {
    Edge a; a.to = v; a.nxt = head[u]; a.len = w; es.push_back(a); head[u] = (int)es.size() - 1;
    Edge b; b.to = u; b.nxt = head[v]; b.len = w; es.push_back(b); head[v] = (int)es.size() - 1;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    head.assign(n + 1, -1);
    es.reserve((size_t)(2 * n + 4));
    for (int i = 0; i < n; i++) {
        int a, b; ll l;
        if (scanf("%d %d %lld", &a, &b, &l) != 3) return 0;
        addEdge(a, b, l);
    }

    // ---------- 1. 拓扑剥叶子，剩下的就是环 ----------
    vector<int> deg(n + 1, 0);
    for (int u = 1; u <= n; u++)
        for (int e = head[u]; e != -1; e = es[e].nxt) deg[u]++;
    vector<char> alive(n + 1, 1);
    queue<int> q;
    for (int u = 1; u <= n; u++) if (deg[u] == 1) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (!alive[u]) continue;
        alive[u] = 0;
        for (int e = head[u]; e != -1; e = es[e].nxt) {
            int v = es[e].to;
            if (alive[v]) { deg[v]--; if (deg[v] == 1) q.push(v); }
        }
    }

    // ---------- 2. 环上顺序 + 环上位置 ----------
    vector<int> cyc;
    {
        int st = -1;
        for (int u = 1; u <= n; u++) if (alive[u]) { st = u; break; }
        if (st >= 0) {
            int cur = st, prev = -1;
            do {
                cyc.push_back(cur);
                int nxt = -1;
                for (int e = head[cur]; e != -1; e = es[e].nxt) {
                    int v = es[e].to;
                    if (alive[v] && v != prev) { nxt = v; break; }
                }
                prev = cur; cur = nxt;
                if (cur < 0) break;
            } while (cur != st);
        }
    }
    int k = (int)cyc.size();
    if (k <= 1) { printf("0.0\n"); return 0; }

    vector<char> isC(n + 1, 0);
    for (int i = 0; i < k; i++) isC[cyc[i]] = 1;

    vector<ll> spos(k, 0);
    ll L = 0;
    for (int i = 0; i < k; i++) {
        int u = cyc[i], w = cyc[(i + 1) % k];
        ll len = 0;
        for (int e = head[u]; e != -1; e = es[e].nxt)
            if (es[e].to == w) { len = es[e].len; break; }
        if (i + 1 < k) spos[i + 1] = spos[i] + len;
        else L = spos[i] + len;
    }

    // ---------- 3. 每棵挂树的 DP：down / up / dep ----------
    vector<int> par(n + 1, -1);
    vector<ll> dep(n + 1, 0), down(n + 1, 0), up(n + 1, 0), parl(n + 1, 0);
    vector<ll> f(k, 0);              // f[i] = 该环点的树高（子树内最深距离）
    vector<vector<int> > ords(k);    // 每棵树的 BFS 序，顺手留作后面算答案

    for (int i = 0; i < k; i++) {
        int v = cyc[i];
        vector<int> &ord = ords[i];
        ord.clear();
        ord.push_back(v);
        par[v] = -1; dep[v] = 0; down[v] = 0; up[v] = LLNEG;
        for (size_t idx = 0; idx < ord.size(); idx++) {
            int x = ord[idx];
            for (int e = head[x]; e != -1; e = es[e].nxt) {
                int y = es[e].to;
                if (isC[y] || y == par[x]) continue;
                par[y] = x; parl[y] = es[e].len;
                dep[y] = dep[x] + es[e].len;
                down[y] = 0; up[y] = 0;
                ord.push_back(y);
            }
        }
        for (int idx = (int)ord.size() - 1; idx >= 1; idx--) {
            int x = ord[idx];
            ll cand = down[x] + parl[x];
            if (cand > down[par[x]]) down[par[x]] = cand;
        }
        f[i] = down[v];
        // 换根求 up（只在本棵树内）
        for (size_t idx = 0; idx < ord.size(); idx++) {
            int x = ord[idx];
            ll b1 = LLNEG, b2 = LLNEG; int bc = -1;
            for (int e = head[x]; e != -1; e = es[e].nxt) {
                int y = es[e].to;
                if (isC[y] || par[y] != x) continue;
                ll cand = down[y] + parl[y];
                if (cand > b1) { b2 = b1; b1 = cand; bc = y; }
                else if (cand > b2) b2 = cand;
            }
            for (int e = head[x]; e != -1; e = es[e].nxt) {
                int y = es[e].to;
                if (isC[y] || par[y] != x) continue;
                ll other = (y == bc) ? b2 : b1;
                ll t = up[x] > other ? up[x] : other;
                up[y] = (t == LLNEG) ? LLNEG : t + parl[y];
            }
        }
    }

    // ---------- 4. M'_i = max_{j != i} ( f[j] + ringdist(i,j) )，双副本 + 单调队列 O(k) ----------
    vector<ll> P(2 * k), W(2 * k);
    for (int j = 0; j < 2 * k; j++) {
        int i = j % k;
        P[j] = spos[i] + (j >= k ? L : 0);
        W[j] = f[i];
    }
    vector<ll> Mp(k, 0);
    {
        vector<int> d1; d1.reserve(k + 1);   // 顺时针半圈：max(W+P)
        vector<int> d2; d2.reserve(k + 1);   // 逆时针半圈：max(W-P)
        size_t h1 = 0, h2 = 0;
        int last1 = -1, last2 = -1;
        int r1 = 0;
        for (int v = 0; v < k; v++) {
            if (r1 < v) r1 = v;
            while (r1 + 1 <= v + k - 1 && 2 * (P[r1 + 1] - P[v]) <= L) r1++;
            while (last1 < r1) {
                last1++;
                ll key = W[last1] + P[last1];
                while (d1.size() > h1 && W[d1.back()] + P[d1.back()] <= key) d1.pop_back();
                d1.push_back(last1);
            }
            while (d1.size() > h1 && d1[h1] < v + 1) h1++;
            ll best = LLNEG;
            if (d1.size() > h1) best = W[d1[h1]] + P[d1[h1]] - P[v];
            // 逆时针半圈：窗口 [r1+1, v+k-1]，值 max(W-P)
            int rightEnd = v + k - 1;
            while (last2 < rightEnd) {
                last2++;
                ll key = W[last2] - P[last2];
                while (d2.size() > h2 && W[d2.back()] - P[d2.back()] <= key) d2.pop_back();
                d2.push_back(last2);
            }
            while (d2.size() > h2 && d2[h2] < r1 + 1) h2++;
            if (d2.size() > h2) {
                ll best2 = L + P[v] + (W[d2[h2]] - P[d2[h2]]);
                if (best2 > best) best = best2;
            }
            Mp[v] = (best == LLNEG) ? 0 : best;
        }
    }

    // ---------- 5. 环上 1-中心：二分 2*R，判 k 个圆环弧是否有公共点 ----------
    ll maxf = 0;
    for (int i = 0; i < k; i++) if (f[i] > maxf) maxf = f[i];

    ll CL2 = 2 * L;   // 双倍坐标下的圆周长

    // 返回 K=2R 是否可行
    struct F {
        int k; ll L, CL2, maxf;
        const vector<ll> *sp, *fp;
    };
    // 直接写 lambda 更省事（C++11 的 lambda 捕获足够）
    auto feasible = [&](ll K) -> bool {
        bool hasNonW = false, hasW = false;
        ll jlo = 0, jhi = CL2;      // 非“含 0”弧的交
        ll Aw = CL2, stC = -1;      // 含 0 弧的交 = [0,Aw] ∪ [stC, CL2)
        for (int i = 0; i < k; i++) {
            ll h = K - 2 * f[i];
            if (h < 0) return false;
            if (h >= L) continue;   // 整个圆环
            ll qq = 2 * spos[i];    // [0, CL2)
            ll d0 = qq < CL2 - qq ? qq : CL2 - qq;
            if (d0 <= h) {
                hasW = true;
                ll e, st;
                if (qq + h < CL2) { e = qq + h; st = CL2 + qq - h; }
                else              { e = qq + h - CL2; st = qq - h; }
                if (e < Aw) Aw = e;
                if (st > stC) stC = st;
            } else {
                hasNonW = true;
                ll a = qq - h, b = qq + h;   // 都在 (0, CL2) 内
                if (a > jlo) jlo = a;
                if (b < jhi) jhi = b;
            }
        }
        if (!hasNonW) return true;
        if (jlo > jhi) return false;
        if (hasW) return (jlo <= Aw) || (jhi >= stC);
        return true;
    };

    ll lo = 0, hi = 2 * maxf + L + 10;
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid; else lo = mid + 1;
    }
    ll ans2 = lo;   // 2 * (环上最优)

    // ---------- 6. 各棵树内部的最优点（含环点为端点） ----------
    for (int i = 0; i < k; i++) {
        const vector<int> &ord = ords[i];
        ll mp = Mp[i];
        for (size_t idx = 0; idx < ord.size(); idx++) {
            int x = ord[idx];
            ll eccT = down[x] > up[x] ? down[x] : up[x];
            ll other = dep[x] + mp;
            ll v2 = 2 * (eccT > other ? eccT : other);
            if (v2 < ans2) ans2 = v2;
            // 该点向上（经父节点、不走当前儿子）能到的最远距离：需要排除当前儿子的分支
            ll b1 = LLNEG, b2 = LLNEG; int bc = -1;
            for (int e = head[x]; e != -1; e = es[e].nxt) {
                int y = es[e].to;
                if (isC[y] || par[y] != x) continue;
                ll cand = down[y] + parl[y];
                if (cand > b1) { b2 = b1; b1 = cand; bc = y; }
                else if (cand > b2) b2 = cand;
            }
            for (int e = head[x]; e != -1; e = es[e].nxt) {
                int y = es[e].to;
                if (isC[y] || par[y] != x) continue;
                ll len = parl[y];
                ll A = down[y] + len;                   // 下坡：A - t
                ll sib = (y == bc) ? b2 : b1;           // 兄弟分支
                ll B = up[x];                           // 树上方向（树外/祖先侧）
                if (sib > B) B = sib;
                if (B < 0) B = 0;                       // 至少能停在 x 本身
                ll E = dep[x] + mp;                     // 出树：E + t
                ll Cc = B > E ? B : E;
                ll d2 = A - Cc;                         // = 2 t*
                ll best2;
                if (d2 < 0)            { ll m = A > Cc ? A : Cc; best2 = 2 * m; }
                else if (d2 > 2 * len) { ll m1 = A - len, m2 = Cc + len; ll m = m1 > m2 ? m1 : m2; best2 = 2 * m; }
                else                   { best2 = A + Cc; }
                if (best2 < ans2) ans2 = best2;
            }
        }
    }

    printf("%lld.%d\n", ans2 / 2, (ans2 % 2) ? 5 : 0);
    return 0;
}
