// LOJ 2081 「JSOI2016」反质数序列
// 最优=最大独立集。奇数+偶数才可能为质数(>2 的质数全为奇数)，故冲突图二分。
// 只有 1+1=2 是奇数+奇数，所以 1 至多留一个（去重成一个 1）。
// 答案 = 顶点数 - 最大匹配 (Konig)，Hopcroft-Karp。
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

static const int MAXV = 3005;
static const int MAXA = 200005;

static bool isp[MAXA];
static bool vis1[MAXV];
static int nLeft, nRight;
static vector<int> adj[MAXV];
static int ml[MAXV], mr[MAXV], dist_[MAXV];

static bool bfs() {
    queue<int> q;
    for (int u = 0; u < nLeft; u++) {
        if (ml[u] == -1) { dist_[u] = 0; q.push(u); }
        else dist_[u] = -1;
    }
    bool found = false;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            int w = mr[v];
            if (w == -1) found = true;
            else if (dist_[w] == -1) { dist_[w] = dist_[u] + 1; q.push(w); }
        }
    }
    return found;
}

static bool dfs(int u) {
    for (int v : adj[u]) {
        int w = mr[v];
        if (w == -1 || (dist_[w] == dist_[u] + 1 && dfs(w))) {
            ml[u] = v; mr[v] = u;
            return true;
        }
    }
    dist_[u] = -1;
    return false;
}

int main() {
    // 筛质数到 2*1e5
    memset(isp, true, sizeof(isp));
    isp[0] = isp[1] = false;
    for (int i = 2; (long long)i * i < MAXA; i++)
        if (isp[i])
            for (int j = i * i; j < MAXA; j += i) isp[j] = false;

    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a;
    a.reserve(n);
    bool hasOne = false;
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        if (x == 1) {
            if (hasOne) continue;  // 至多保留一个 1
            hasOne = true;
        }
        a.push_back(x);
    }
    // 二分：奇数左 / 偶数右
    vector<int> L, R;
    for (int x : a) (x & 1) ? L.push_back(x) : R.push_back(x);
    nLeft = (int)L.size(); nRight = (int)R.size();
    for (int i = 0; i < nLeft; i++) {
        adj[i].clear();
        for (int j = 0; j < nRight; j++)
            if (isp[L[i] + R[j]]) adj[i].push_back(j);
    }
    for (int i = 0; i < nLeft; i++) ml[i] = -1;
    for (int j = 0; j < nRight; j++) mr[j] = -1;
    int match = 0;
    while (bfs()) {
        for (int u = 0; u < nLeft; u++)
            if (ml[u] == -1 && dfs(u)) match++;
    }
    printf("%d\n", (int)a.size() - match);
    return 0;
}
