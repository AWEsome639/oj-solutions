// LOJ 2052 「HNOI2016」矿区
// 平面图转对偶图：围面 -> 对偶图 DFS/BFS 生成树 -> 树上子树和（面积、面积平方）
// 查询：沿逆时针多边形边界，对每条树边（该树边把对偶树切成"块"）累计
//   左面是对偶生成树的孩子 => +子树和；右面是孩子（在外部）=> -子树和。
// 面积用 A = 2*area（整数），答案 = sum(A^2) / (2*sum(A))。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static char *ibuf;
static size_t ipos, ilen;

static inline ll rd() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    bool neg = false;
    if (ipos < ilen && ibuf[ipos] == '-') { neg = true; ipos++; }
    ll x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; }
    return neg ? -x : x;
}

static lll gcd128(lll a, lll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { lll t = a % b; a = b; b = t; }
    return a;
}

static void print128(lll x) {
    if (x == 0) { putchar('0'); return; }
    if (x < 0) { putchar('-'); x = -x; }
    char s[48];
    int t = 0;
    while (x > 0) { s[t++] = char('0' + (int)(x % 10)); x /= 10; }
    while (t > 0) putchar(s[--t]);
}

int main() {
    const size_t BUFSZ = 1u << 26;
    ibuf = (char *)malloc(BUFSZ);
    ilen = fread(ibuf, 1, BUFSZ, stdin);
    ipos = 0;

    int n = (int)rd(), m = (int)rd(), k = (int)rd();
    vector<int> X(n), Y(n);
    for (int i = 0; i < n; i++) { X[i] = (int)rd(); Y[i] = (int)rd(); }

    int M2 = 2 * m;
    vector<int> U(M2), V(M2);
    vector<vector<int>> adj(n);
    for (int e = 0; e < m; e++) {
        int a = (int)rd() - 1, b = (int)rd() - 1;
        U[2 * e] = a; V[2 * e] = b;
        U[2 * e + 1] = b; V[2 * e + 1] = a;
        adj[a].push_back(2 * e);
        adj[b].push_back(2 * e + 1);
    }

    // 按极角排序每点出边（逆时针）
    vector<double> ang(M2);
    for (int h = 0; h < M2; h++)
        ang[h] = atan2((double)Y[V[h]] - Y[U[h]], (double)X[V[h]] - X[U[h]]);
    for (int u = 0; u < n; u++) {
        auto &A = adj[u];
        sort(A.begin(), A.end(), [&](int h1, int h2) { return ang[h1] < ang[h2]; });
    }
    vector<int> posInAdj(M2);
    for (int u = 0; u < n; u++)
        for (int i = 0; i < (int)adj[u].size(); i++) posInAdj[adj[u][i]] = i;

    // 围面：面的边界 = 有向边序列；取反向边在出边表中的前一条（顺时针下一条）
    vector<int> faceOf(M2, -1);
    vector<ll> faceArea;
    faceArea.reserve(m + 1);
    int F = 0;
    for (int h0 = 0; h0 < M2; h0++) {
        if (faceOf[h0] >= 0) continue;
        ll area = 0;
        int cur = h0;
        do {
            faceOf[cur] = F;
            int u = U[cur], v = V[cur];
            area += (ll)X[u] * Y[v] - (ll)X[v] * Y[u];
            int r = cur ^ 1;
            int p = posInAdj[r];
            int d = (int)adj[v].size();
            cur = adj[v][(p - 1 + d) % d];
        } while (cur != h0);
        faceArea.push_back(area);
        F++;
    }

    // 外部面 = 有向面积为负（唯一）
    int root = 0;
    for (int f = 0; f < F; f++) if (faceArea[f] < faceArea[root]) root = f;

    // 对偶图 CSR
    vector<int> deg(F + 1, 0);
    for (int e = 0; e < m; e++) {
        int f0 = faceOf[2 * e], f1 = faceOf[2 * e + 1];
        if (f0 != f1) { deg[f0]++; deg[f1]++; }
    }
    vector<int> off(F + 1, 0);
    for (int f = 0; f < F; f++) off[f + 1] = off[f] + deg[f];
    vector<int> dNbr(off[F]), dEdge(off[F]);
    {
        vector<int> ptr(off.begin(), off.end() - 1);
        for (int e = 0; e < m; e++) {
            int f0 = faceOf[2 * e], f1 = faceOf[2 * e + 1];
            if (f0 == f1) continue;
            dNbr[ptr[f0]] = f1; dEdge[ptr[f0]] = e; ptr[f0]++;
            dNbr[ptr[f1]] = f0; dEdge[ptr[f1]] = e; ptr[f1]++;
        }
    }

    // 对偶图 BFS 生成树，根为外部面；标记每条树边"孩子面所在一侧"的半边
    vector<int> par(F, -2), order;
    order.reserve(F);
    vector<char> treeChildHalf(M2, 0);
    par[root] = -1;
    order.push_back(root);
    for (size_t qi = 0; qi < order.size(); qi++) {
        int f = order[qi];
        for (int j = off[f]; j < off[f + 1]; j++) {
            int g = dNbr[j];
            if (par[g] != -2) continue;
            par[g] = f;
            order.push_back(g);
            int e = dEdge[j];
            if (faceOf[2 * e] == g) treeChildHalf[2 * e] = 1;
            else treeChildHalf[2 * e + 1] = 1;
        }
    }

    // 子树和：面积和、面积平方和（A = 2*area，Q = A*A）
    vector<lll> gA(F, 0), gQ(F, 0);
    for (int i = F - 1; i >= 0; i--) {
        int f = order[i];
        lll a = (lll)faceArea[f];
        gA[f] += a;
        gQ[f] += a * a;
        int p = par[f];
        if (p >= 0) { gA[p] += gA[f]; gQ[p] += gQ[f]; }
    }

    // (u,v) 有向边 -> 半边编号 的查询结构
    ll N1 = (ll)n + 1;
    vector<unsigned long long> hs(M2);
    for (int h = 0; h < M2; h++)
        hs[h] = (((unsigned long long)U[h] * N1 + V[h]) << 21) | (unsigned long long)h;
    sort(hs.begin(), hs.end());
    auto findHalf = [&](int u, int v) -> int {
        unsigned long long key = ((unsigned long long)u * N1 + v) << 21;
        auto it = lower_bound(hs.begin(), hs.end(), key);
        if (it != hs.end() && ((*it) >> 21) == (key >> 21)) return (int)((*it) & ((1u << 21) - 1));
        return -1;
    };

    long long P = 0; // 上一问答案的分子 (mod n 足够)
    vector<int> verts;
    for (int qi = 0; qi < k; qi++) {
        ll c = rd();
        long long cp = ((c % n) + P) % n;
        int d = (int)cp + 1;
        verts.resize(d);
        for (int i = 0; i < d; i++) {
            ll z = rd();
            verts[i] = (int)(((z % n) + P) % n);
        }
        lll sumA = 0, sumQ = 0;
        for (int i = 0; i < d; i++) {
            int u = verts[i], v = verts[(i + 1) % d];
            int h = findHalf(u, v);
            if (h < 0) continue;
            if (treeChildHalf[h]) {
                sumA += gA[faceOf[h]];
                sumQ += gQ[faceOf[h]];
            } else if (treeChildHalf[h ^ 1]) {
                sumA -= gA[faceOf[h ^ 1]];
                sumQ -= gQ[faceOf[h ^ 1]];
            }
        }
        lll num = sumQ, den = 2 * sumA;
        lll g = gcd128(num, den);
        if (g) { num /= g; den /= g; }
        P = (long long)(num % n);
        print128(num); putchar(' '); print128(den); putchar('\n');
    }
    return 0;
}
