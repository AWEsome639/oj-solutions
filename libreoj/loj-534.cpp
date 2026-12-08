// LOJ-534 「LibreOJ Round #6」花团
// 操作 1 v w e：在第 i 次操作加入物品，第 e 次操作结束后移除 => 存活区间 [i, e]。
// 询问：当前物品集里「体积和恰为 v」是否存在、以及最大价值和。
//
// T=0（离线）：时间线段树分治 + 0/1 背包。每个物品挂到 O(log q) 个结点上，
//   DFS 时继承 dp 数组（dp[x] = 体积和恰为 x 的最大价值，-1 表示不可达），
//   到叶子（一次操作）时回答该时刻的询问。
// T=1（强制在线）：无法离线，按时间顺序维护已加入物品，每次询问对存活物品做 0/1 背包
//   （只算到询问体积 v 为止，体积 > v 的物品直接忽略）。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static int q, maxv, T;

struct Item { int v, w, e; };

// ---------- T=0 : 时间线段树分治 ----------
static vector<pair<int,int> > nd[60005]; // 结点上的物品 (v,w)
static int opKind[15005];   // 0=add,1=query
static int qv[15005];       // 询问体积

static void addRange(int p, int l, int r, int ql, int qr, const pair<int,int>& it) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { nd[p].push_back(it); return; }
    int mid = (l + r) >> 1;
    addRange(p << 1, l, mid, ql, qr, it);
    addRange(p << 1 | 1, mid + 1, r, ql, qr, it);
}

static void dfs(int p, int l, int r, vector<int>& par) {
    vector<int> dp(par);              // 继承父结点
    for (size_t k = 0; k < nd[p].size(); k++) {
        int v = nd[p][k].first, w = nd[p][k].second;
        for (int j = maxv; j >= v; j--)
            if (dp[j - v] >= 0) dp[j] = max(dp[j], dp[j - v] + w);
    }
    if (l == r) {
        if (opKind[l] == 1) {
            int v = qv[l];
            if (v <= maxv && dp[v] >= 0) printf("1 %d\n", dp[v]);
            else printf("0 0\n");
        }
        return;
    }
    int mid = (l + r) >> 1;
    dfs(p << 1, l, mid, dp);
    dfs(p << 1 | 1, mid + 1, r, dp);
}

static void solveOffline() {
    // 先读入全部操作（T=0 无需解码）
    vector<Item> its;
    for (int i = 1; i <= q; i++) {
        int op; scanf("%d", &op);
        if (op == 1) {
            int v, w, e; scanf("%d %d %d", &v, &w, &e);
            opKind[i] = 0;
            if (e < i) e = i;
            its.push_back((Item){v, w, e});
        } else {
            int v; scanf("%d", &v);
            opKind[i] = 1; qv[i] = v;
        }
    }
    int cnt = 0;
    for (int i = 1; i <= q; i++) if (opKind[i] == 0) { /* index by insertion order */ }
    // 物品按读入顺序即操作顺序
    {
        int idx = 0;
        for (int i = 1; i <= q; i++) {
            if (opKind[i] != 0) continue;
            Item &it = its[idx++];
            if (it.e >= i + 1) addRange(1, 1, q, i + 1, it.e, make_pair(it.v, it.w));
        }
    }
    vector<int> base(maxv + 1, -1);
    base[0] = 0;
    dfs(1, 1, q, base);
}

// ---------- T=1 : 在线暴力背包 ----------
static void solveOnline() {
    vector<Item> all;
    int lastans = 0;
    for (int i = 1; i <= q; i++) {
        int op; scanf("%d", &op);
        long long d = (long long)T * lastans;
        if (op == 1) {
            long long v, w, e;
            scanf("%lld %lld %lld", &v, &w, &e);
            v -= d; w -= d; e -= d;
            Item it; it.v = (int)v; it.w = (int)w; it.e = (int)e;
            all.push_back(it);
        } else {
            long long v; scanf("%lld", &v); v -= d;
            int vv = (int)v;
            // 收集存活物品（插入时间隐式 <= i，因为已加入）
            vector<int> dp(vv + 1, -1); dp[0] = 0;
            for (size_t k = 0; k < all.size(); k++) {
                const Item &it = all[k];
                if (it.e < i) continue;           // 已移除
                if (it.v > vv || it.v <= 0) continue;
                for (int j = vv; j >= it.v; j--)
                    if (dp[j - it.v] >= 0) dp[j] = max(dp[j], dp[j - it.v] + it.w);
            }
            if (vv >= 0 && vv <= maxv && dp[vv] >= 0) {
                printf("1 %d\n", dp[vv]);
                lastans = 1 ^ dp[vv];
            } else {
                printf("0 0\n");
                lastans = 0;
            }
        }
    }
}

int main() {
    if (scanf("%d %d %d", &q, &maxv, &T) != 3) return 0;
    if (T == 0) solveOffline();
    else solveOnline();
    return 0;
}
