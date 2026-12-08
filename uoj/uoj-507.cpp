// UOJ #507 【JOISC2020】星座 3
//
// 两个星星 (x1,y1),(x2,y2) 能不涂黑而共存的充要条件：
//   它们之间（x 区间内）存在一列 A >= min(y1,y2)。
// 把 A 建成最大笛卡尔树（父 >= 子，中序 = 下标）。对每颗星星定义一条“路”：
//   从叶子 x 一直向上，直到第一个 A >= y 的祖先为止（不含）。
// 则两颗星星冲突 <=> LCA(x1,x2) 在两条路上 <=> 两条路的点集相交。
// 所以问题 = 在树上选最大权和的两两点不相交的“向上路”。
//
// 树形 DP（bottom-up）：
//   S(v)     = Σ_{c child(v)} mx[c]
//   mx[v]    = 不向上伸出路时子树最优“保留权和”
//   R(p,v)   = 星星 p 的路经过 v 时，子树内该方案保留权和
//            = R(p,c) + (S(v) - mx[c])   （c 为路上进入 v 的孩子）
//            = c_p + S(v)                （x_p == v）
//   mx[v]    = max( S(v), max_{u_p = v} R(p,v) )
// 每个节点维护一个“经过 v 且还要继续向上”的星星集合（带整体加标记的左偏堆，
// 按 y 小根堆）；y <= A[parent(v)] 的星星就在 v 结束，弹出来取 max 即可。
//
// 复杂度 O((N+M) log M)

#include <cstdio>
#include <cstddef>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 200005;

int n, m;
int A[MAXN];
int lc[MAXN], rc[MAXN], par[MAXN];
long long mx[MAXN];  // 不向上伸出路时的最优保留权和

// ---------------- 带“整体加”标记的左偏堆（按 y 小根） ----------------
int hy[MAXN], hleft[MAXN], hright[MAXN], hdist[MAXN];
long long hval[MAXN], htag[MAXN];
int hcnt = 0;

int newNode(int y, long long v) {
    ++hcnt;
    hy[hcnt] = y;
    hval[hcnt] = v;
    htag[hcnt] = 0;
    hleft[hcnt] = hright[hcnt] = 0;
    hdist[hcnt] = 1;
    return hcnt;
}

void applyTag(int h, long long d) {
    if (!h) return;
    hval[h] += d;
    htag[h] += d;
}

void pushDown(int h) {
    if (htag[h] != 0) {
        applyTag(hleft[h], htag[h]);
        applyTag(hright[h], htag[h]);
        htag[h] = 0;
    }
}

int mergeHeap(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (hy[a] > hy[b]) swap(a, b);
    pushDown(a);
    hright[a] = mergeHeap(hright[a], b);
    if (hdist[hleft[a]] < hdist[hright[a]]) swap(hleft[a], hright[a]);
    hdist[a] = hdist[hright[a]] + 1;
    return a;
}

int popHeap(int a) {
    pushDown(a);
    int t = mergeHeap(hleft[a], hright[a]);
    hleft[a] = hright[a] = 0;
    hdist[a] = 1;
    htag[a] = 0;
    return t;
}

int hroot[MAXN];
int ordBuf[MAXN], stkBuf[MAXN];

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        if (scanf("%d", &A[i]) != 1) return 0;
        lc[i] = rc[i] = par[i] = 0;
    }
    if (scanf("%d", &m) != 1) return 0;

    vector<vector<pair<int, long long> > > stars(n + 1);
    long long total = 0;
    for (int j = 0; j < m; j++) {
        int x, y;
        long long c;
        if (scanf("%d %d %lld", &x, &y, &c) != 3) return 0;
        stars[x].push_back(make_pair(y, c));
        total += c;
    }

    // 最大笛卡尔树（父 >= 子，中序为下标顺序）
    int top = 0;
    for (int i = 1; i <= n; i++) {
        int last = 0;
        while (top > 0 && A[stkBuf[top - 1]] < A[i]) last = stkBuf[--top];
        lc[i] = last;
        if (last) par[last] = i;
        if (top > 0) {
            rc[stkBuf[top - 1]] = i;
            par[i] = stkBuf[top - 1];
        }
        stkBuf[top++] = i;
    }
    int root = (top > 0) ? stkBuf[0] : 1;

    // 显式栈求逆序（子先父后）
    int cnt = 0, sp = 0;
    stkBuf[sp++] = root;
    while (sp > 0) {
        int v = stkBuf[--sp];
        ordBuf[cnt++] = v;
        if (lc[v]) stkBuf[sp++] = lc[v];
        if (rc[v]) stkBuf[sp++] = rc[v];
    }

    for (int k = cnt - 1; k >= 0; k--) {
        int v = ordBuf[k];
        long long S = 0;
        if (lc[v]) S += mx[lc[v]];
        if (rc[v]) S += mx[rc[v]];

        int h = 0;
        if (lc[v] && hroot[lc[v]]) {
            applyTag(hroot[lc[v]], S - mx[lc[v]]);
            h = mergeHeap(h, hroot[lc[v]]);
        }
        if (rc[v] && hroot[rc[v]]) {
            applyTag(hroot[rc[v]], S - mx[rc[v]]);
            h = mergeHeap(h, hroot[rc[v]]);
        }
        for (std::size_t t = 0; t < stars[v].size(); t++) {
            int y = stars[v][t].first;
            long long c = stars[v][t].second;
            if (y > A[v]) h = mergeHeap(h, newNode(y, c + S));
        }

        // y <= A[parent(v)] 的星星在 v 结束（真实根上全部结束）
        long long T = par[v] ? (long long)A[par[v]] : (long long)4e18;
        long long best = -1;
        while (h && (long long)hy[h] <= T) {
            if (hval[h] > best) best = hval[h];
            h = popHeap(h);
        }

        mx[v] = (S > best) ? S : best;
        hroot[v] = h;
    }

    printf("%lld\n", total - mx[root]);
    return 0;
}
