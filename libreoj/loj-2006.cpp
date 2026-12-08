// loj-2006 「SCOI2015」小凸玩矩阵
// 题意：N x M 矩阵 (N<=M)，选 N 个数，任意两数不同行不同列，
//       求这 N 个数中第 K 大的最小值。
// 做法：二分答案 X，判定“能否选出 N 个数且其中至少 N-K+1 个 <= X”。
//       只需在 A[i][j] <= X 的二分图上求最大匹配 >= N-K+1（剩余 K-1 个位置
//       总能补满：剩余行 K-1 个，剩余列 >= M-(N-K+1) >= K-1）。
//       匹配用 Hopcroft-Karp；答案在矩阵出现过的值里二分。
// 复杂度 O(log(NM) * (NM) * sqrt(N+M))。
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

static const int MAXN = 255;
static const int INF = 0x3f3f3f3f;

int N, M, K;
int A[MAXN][MAXN];
int vals[MAXN * MAXN], vcnt;

int pairU[MAXN], pairL[MAXN], distU[MAXN];
vector<int> adj[MAXN];

bool bfs() {
    queue<int> q;
    for (int u = 1; u <= N; u++) {
        if (pairU[u] == 0) {
            distU[u] = 0;
            q.push(u);
        } else {
            distU[u] = INF;
        }
    }
    bool found = false;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (pairL[v] == 0) {
                found = true;
            } else if (distU[pairL[v]] == INF) {
                distU[pairL[v]] = distU[u] + 1;
                q.push(pairL[v]);
            }
        }
    }
    return found;
}

bool dfs(int u) {
    for (size_t i = 0; i < adj[u].size(); i++) {
        int v = adj[u][i];
        if (pairL[v] == 0 ||
            (distU[pairL[v]] == distU[u] + 1 && dfs(pairL[v]))) {
            pairU[u] = v;
            pairL[v] = u;
            return true;
        }
    }
    distU[u] = INF;
    return false;
}

// 是否存在大小 >= need 的匹配，只用 A[i][j] <= X 的边
bool check(int X) {
    for (int u = 1; u <= N; u++) {
        adj[u].clear();
        for (int v = 1; v <= M; v++)
            if (A[u][v] <= X) adj[u].push_back(v);
    }
    memset(pairU, 0, sizeof(int) * (N + 1));
    memset(pairL, 0, sizeof(int) * (M + 1));
    int match = 0;
    while (bfs()) {
        for (int u = 1; u <= N; u++)
            if (pairU[u] == 0 && dfs(u)) match++;
    }
    return match >= N - K + 1;
}

int main() {
    scanf("%d %d %d", &N, &M, &K);
    vcnt = 0;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= M; j++) {
            scanf("%d", &A[i][j]);
            vals[vcnt++] = A[i][j];
        }
    sort(vals, vals + vcnt);
    vcnt = (int)(unique(vals, vals + vcnt) - vals);
    int lo = 0, hi = vcnt - 1, ans = vcnt - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (check(vals[mid])) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    printf("%d\n", vals[ans]);
    return 0;
}
