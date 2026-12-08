// LOJ 2097 「CQOI2015」任务查询系统
// 可持久化线段树(按优先级坐标), 时间轴版本
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

static const int MAXM = 100005;
static const int MAXNODE = 4200000;

int lc[MAXNODE], rc[MAXNODE], cnt[MAXNODE];
long long sm[MAXNODE];
int nodeCnt = 0;
int prio[MAXM];   // 压缩坐标 -> 原优先级

int update(int prev, int l, int r, int pos, int d, long long val) {
    int cur = ++nodeCnt;
    lc[cur] = lc[prev]; rc[cur] = rc[prev];
    cnt[cur] = cnt[prev] + d;
    sm[cur] = sm[prev] + (long long)d * val;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = update(lc[prev], l, mid, pos, d, val);
    else rc[cur] = update(rc[prev], mid + 1, r, pos, d, val);
    return cur;
}

// 前 k 小的优先级之和 (k < cnt[root])
long long query(int root, int l, int r, int k) {
    if (k <= 0 || root == 0) return 0;
    if (cnt[root] <= k) return sm[root];
    if (l == r) return (long long)k * prio[l];
    int mid = (l + r) >> 1;
    int cl = cnt[lc[root]];
    if (k <= cl) return query(lc[root], l, mid, k);
    return sm[lc[root]] + query(rc[root], mid + 1, r, k - cl);
}

static int S[MAXM], E[MAXM], P[MAXM];
static vector<int> addAt[MAXM], delAt[MAXM];
static int ver[100005];

int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    vector<int> allp;
    allp.reserve(m);
    for (int i = 1; i <= m; i++) {
        scanf("%d %d %d", &S[i], &E[i], &P[i]);
        allp.push_back(P[i]);
    }
    sort(allp.begin(), allp.end());
    allp.erase(unique(allp.begin(), allp.end()), allp.end());
    int K = (int)allp.size();
    for (int i = 1; i <= K; i++) prio[i] = allp[i - 1];
    for (int i = 1; i <= m; i++) {
        int p = (int)(lower_bound(allp.begin(), allp.end(), P[i]) - allp.begin()) + 1;
        addAt[S[i]].push_back(i);
        if (E[i] + 1 <= n) delAt[E[i] + 1].push_back(i);
        P[i] = p;   // 存坐标
    }
    int cur = 0;
    ver[0] = 0;
    for (int t = 1; t <= n; t++) {
        for (size_t j = 0; j < addAt[t].size(); j++) {
            int id = addAt[t][j];
            cur = update(cur, 1, K, P[id], +1, prio[P[id]]);
        }
        for (size_t j = 0; j < delAt[t].size(); j++) {
            int id = delAt[t][j];
            cur = update(cur, 1, K, P[id], -1, prio[P[id]]);
        }
        ver[t] = cur;
    }
    long long Pre = 1;
    for (int i = 1; i <= n; i++) {
        int X, A, B, C;
        scanf("%d %d %d %d", &X, &A, &B, &C);
        long long k = 1 + ((long long)A * Pre + B) % C;
        int r = ver[X];
        long long ans;
        if (k >= cnt[r]) ans = sm[r];
        else ans = query(r, 1, K, (int)k);
        printf("%lld\n", ans);
        Pre = ans;
    }
    return 0;
}
