// LOJ 566 「LibreOJ Round #10」yanQval 的生成树
// 结论：答案 = max over 生成森林 F 且 |F| = 2*eds (eds = floor((n-1)/2)) 的
//        "max over 把 F 边分成 eds 白 + eds 黑 的 (sum_white w - sum_black w)"。
// 因为离差 = 最大 eds 条边权 - 最小 eds 条边权（中位数性质）；n 偶时生成树多出的那条边可去掉，
// 得 n-2 边的森林且离差不变（可证明）。
// 参数化：wqs 二分 C，白边权 = w，黑边权 = C - w；Kruskal 取 2*eds 条最大权边，
// 等价于最大化 V(F) + C * (#黑)。二分最小的 C 使 #黑 >= eds，答案 = 总权 - eds*C。
// 复杂度 O(m log(maxw) α(n)).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 200005, MAXM = 500005;
int n, m, eds;

struct Edge { int u, v, w; } e[MAXM];
// 按 w 降序
static bool cmpW(const Edge &a, const Edge &b) { return a.w > b.w; }

int fa[MAXN];   // 根存负的连通块大小
inline void dsuInit() {
    for (int i = 1; i <= n; i++) fa[i] = -1;
}
inline int find(int x) {
    int r = x;
    while (fa[r] >= 0) r = fa[r];
    while (fa[x] >= 0) { int nx = fa[x]; fa[x] = r; x = nx; }
    return r;
}
inline bool unite(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return false;
    if (fa[fx] > fa[fy]) swap(fx, fy);   // fa 更负的更大
    fa[fx] += fa[fy];
    fa[fy] = fx;
    return true;
}

ll res;
// 返回：贪心解中黑边数是否 >= eds
bool check(ll C) {
    dsuInit();
    int cnt = 0, wcnt = 0, l = 1, r = m;
    res = 0;
    int need = eds << 1;
    while (l <= r) {
        int idx, wgt; bool black = false;
        if ((ll)e[l].w > C - e[r].w) {
            idx = l; wgt = e[l].w; l++;
        } else {
            idx = r; black = true; wgt = (int)(C - e[r].w); r--;
        }
        if (unite(e[idx].u, e[idx].v)) {
            res += wgt;
            wcnt += black;
            if (++cnt == need) break;
        }
    }
    res -= (ll)eds * C;
    return wcnt >= eds;
}

// ---------------- 快速输入（流式，防大输入截断） ----------------
static char inBuf[1 << 20];
static int inLen = 0, inPos = 0;
inline int gc() {
    if (inPos >= inLen) { inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin); inPos = 0; if (inLen <= 0) return -1; }
    return inBuf[inPos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    n = readInt(); m = readInt();
    eds = (n - 1) >> 1;
    for (int i = 1; i <= m; i++) { e[i].u = readInt(); e[i].v = readInt(); e[i].w = readInt(); }
    if (eds == 0) { printf("0\n"); return 0; }
    sort(e + 1, e + m + 1, cmpW);

    ll ans = 0;
    ll lo = 0, hi = 2000000000LL;
    while (lo <= hi) {
        ll mid = (lo + hi) >> 1;
        if (check(mid)) { ans = res; hi = mid - 1; }
        else lo = mid + 1;
    }
    printf("%lld\n", ans);
    return 0;
}
