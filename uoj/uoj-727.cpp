// UOJ #727 【JOISC2022】团队竞技
// 普通 stdin/stdout，非交互、无 SPJ、无附件 grader。
//
// 题意：选三只海狸，每人恰好有一项能力值严格大于另外两人的对应值；
//   总分 = max X + max Y + max Z，求最大总分，无解 -1。
// 等价双射 (p,q,r)：X_p > X_q,X_r ; Y_q > Y_p,Y_r ; Z_r > Z_p,Z_q ；总分 = X_p+Y_q+Z_r。
//
// 关键引理（本解核心）：
// 固定 p，令 S={x<X_p}，G(y) = max{z_c : c∈S, y_c<y}（y 上的前缀最大，非降阶梯）。
//   · q 可用 ⇔ z_q < G(y_q)（"被支配"），此时最优 r = 取到 G(y_q) 的那只，得 y_q+G(y_q)；
//   · 若 y1<y2 且两只都可用，则 y2+G(y2) ≥ y2+G(y1) > y1+G(y1) ⇒ **val 对 y 严格单调**。
//   ⇒ 后缀询问 "y_q>t" 的最大 val，只要取 **y 最大的那个可用 q** 即可。
//   · 约束 G(y_q)>z_p ⇔ y_q > ymin(z_p) := min{y_c : c∈S, z_c>z_p}（非降性）⇒ 与 y_q>Y_p 合并成 y 后缀。
//
// 维护：
//   1) G：区间赋值（std::map 维护阶梯），插入 z_c 时把 (y_c,·) 上 G<z_c 的区间整体赋为 z_c（均摊 O(1) 个区间）；
//   2) 每只海狸"何时变可用"：该点 z 与所在 y 的当前 G 比较，G 只增 ⇒ 每点一生只翻转一次；按 y 每格一个
//      z 小根堆 + 线段树"区间找最小 z < v"定位翻转点，总翻转 O(N)；
//   3) 可用点集只需记"最大 y"（因为 val 对 y 单调）⇒ 一个整数；
//   4) ymin(z_p)：按 z 建线段树存 min y，后缀 min 查询。
// 复杂度 O(N log N)。

#include <algorithm>
#include <climits>
#include <cstdio>
#include <functional>
#include <map>
#include <queue>
#include <vector>

static const int INF = INT_MAX;

// 线段树：区间最小值 + 「[l,r) 内第一个 < v 的位置」
struct MinPosSeg {
    int n;
    std::vector<int> t;
    void init(int n_) { n = n_; t.assign(4 * n + 4, INF); }
    void upd(int node, int nl, int nr, int pos, int val) {
        if (nr - nl == 1) { t[node] = val; return; }
        int mid = (nl + nr) >> 1;
        if (pos < mid) upd(node * 2, nl, mid, pos, val);
        else upd(node * 2 + 1, mid, nr, pos, val);
        t[node] = std::min(t[node * 2], t[node * 2 + 1]);
    }
    void upd(int pos, int val) { upd(1, 0, n, pos, val); }
    int firstLess(int node, int nl, int nr, int l, int r, int v) const {
        if (nr <= l || r <= nl || t[node] >= v) return -1;
        if (nr - nl == 1) return nl;
        int mid = (nl + nr) >> 1;
        int res = firstLess(node * 2, nl, mid, l, r, v);
        if (res >= 0) return res;
        return firstLess(node * 2 + 1, mid, nr, l, r, v);
    }
    int firstLess(int l, int r, int v) const {
        if (l >= r) return -1;
        return firstLess(1, 0, n, l, r, v);
    }
};

// 线段树：单点取 min + 后缀 min 查询
struct SufMinSeg {
    int sz;
    std::vector<int> t;
    void init(int m) {
        sz = 1;
        while (sz < m) sz <<= 1;
        t.assign(2 * sz, INF);
    }
    void upd(int pos, int val) {
        int p = pos + sz;
        if (val >= t[p]) return;
        t[p] = val;
        for (p >>= 1; p; p >>= 1) {
            int nv = std::min(t[p * 2], t[p * 2 + 1]);
            if (t[p] == nv) break;
            t[p] = nv;
        }
    }
    int query(int l, int r) const {  // min over [l, r)
        int res = INF;
        for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = std::min(res, t[l++]);
            if (r & 1) res = std::min(res, t[--r]);
        }
        return res;
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    std::vector<int> X(n), Y(n), Z(n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%d %d %d", &X[i], &Y[i], &Z[i]) != 3) return 0;
    }

    // y 压缩 → 位置
    std::vector<int> ys(Y);
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    const int P = (int)ys.size();
    std::vector<int> posOf(n);
    for (int i = 0; i < n; ++i) posOf[i] = (int)(std::lower_bound(ys.begin(), ys.end(), Y[i]) - ys.begin());

    // z 压缩
    std::vector<int> zs(Z);
    std::sort(zs.begin(), zs.end());
    zs.erase(std::unique(zs.begin(), zs.end()), zs.end());
    const int M = (int)zs.size();
    std::vector<int> zIdx(n);
    for (int i = 0; i < n; ++i) zIdx[i] = (int)(std::lower_bound(zs.begin(), zs.end(), Z[i]) - zs.begin());

    // 按 x 升序分组处理：查询用 S={x<X_p}，随后整组插入
    std::vector<int> ord(n);
    for (int i = 0; i < n; ++i) ord[i] = i;
    std::sort(ord.begin(), ord.end(), [&](int a, int b) { return X[a] < X[b]; });

    MinPosSeg mn;                 // 每个 y 格「尚未可用点的最小 z」
    mn.init(P);
    SufMinSeg zmin;               // 每个 z 值上的最小 y
    zmin.init(M);
    std::vector<std::priority_queue<int, std::vector<int>, std::greater<int> > > hp(P);  // 每格 z 小根堆
    std::vector<int> leafMin(P, INF);

    std::map<int, int> G;         // 阶梯：起点 → 值；G 值只有 -1（无点）与正的 z
    G[0] = -1;
    int maxElig = -1;             // 可用点（z_q<G(y_q)）中最大的 y 位置
    long long ans = -1;

    // 点查询 G(pos)
    auto gAt = [&](int pos) -> int {
        std::map<int, int>::iterator it = G.upper_bound(pos);
        --it;
        return it->second;
    };
    // 第一个 >= l 且 G(pos) >= v 的位置，无则 P
    auto firstGE = [&](int l, int v) -> int {
        if (l >= P) return P;
        std::map<int, int>::iterator it = G.upper_bound(l);
        --it;
        if (it->second >= v) return l;
        ++it;
        while (it != G.end() && it->second < v) ++it;
        return it == G.end() ? P : it->first;
    };
    // G[l, r) := v（调用方保证该区间内旧值全 < v）
    auto assignG = [&](int l, int r, int v) {
        if (l >= r) return;
        std::map<int, int>::iterator it = G.upper_bound(l);
        --it;
        if (it->first < l) G[l] = it->second;   // 在 l 处劈开
        std::map<int, int>::iterator jt = G.lower_bound(l);
        while (jt != G.end() && jt->first < r) jt = G.erase(jt);
        G[l] = v;
    };
    // 在 [l,r) 上把所有 z < v 的点翻成「可用」（G 刚被抬到 v）
    auto flipRange = [&](int l, int r, int v) {
        while (l < r) {
            int p = mn.firstLess(l, r, v);
            if (p < 0) break;
            while (!hp[p].empty() && hp[p].top() < v) hp[p].pop();
            leafMin[p] = hp[p].empty() ? INF : hp[p].top();
            mn.upd(p, leafMin[p]);
            if (p > maxElig) maxElig = p;
            l = p + 1;
        }
    };

    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && X[ord[j]] == X[ord[i]]) ++j;
        // ---- 查询：本组每只当 p ----
        for (int k = i; k < j; ++k) {
            const int p = ord[k];
            const int yminY = zmin.query(zIdx[p] + 1, M);   // min y among S 且 z>Z_p
            if (yminY == INF) continue;                     // 没有可当 r 的点
            int tpos = posOf[p];                            // y_q > Y_p
            const int yposIdx = (int)(std::lower_bound(ys.begin(), ys.end(), yminY) - ys.begin());
            if (yposIdx > tpos) tpos = yposIdx;             // y_q > ymin
            if (maxElig > tpos) {
                long long cand = (long long)X[p] + (long long)ys[maxElig] + (long long)gAt(maxElig);
                if (cand > ans) ans = cand;
            }
        }
        // ---- 插入本组 ----
        for (int k = i; k < j; ++k) {
            const int c = ord[k];
            const int pos = posOf[c], zc = Z[c];
            hp[pos].push(zc);
            if (zc < leafMin[pos]) {
                leafMin[pos] = zc;
                mn.upd(pos, zc);
            }
            // 新点自身可能立刻可用（G(pos) 已 > zc）
            const int g0 = gAt(pos);
            if (leafMin[pos] < g0) {
                while (!hp[pos].empty() && hp[pos].top() < g0) hp[pos].pop();
                leafMin[pos] = hp[pos].empty() ? INF : hp[pos].top();
                mn.upd(pos, leafMin[pos]);
                if (pos > maxElig) maxElig = pos;
            }
            zmin.upd(zIdx[c], Y[c]);
            // 后缀 chmax：G(y>y_c) := max(G, z_c)
            const int r = firstGE(pos + 1, zc);
            if (pos + 1 < r) {
                assignG(pos + 1, r, zc);
                flipRange(pos + 1, r, zc);
            }
        }
        i = j;
    }

    printf("%lld\n", ans);
    return 0;
}
