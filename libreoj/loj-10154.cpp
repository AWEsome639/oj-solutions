// LOJ 10154 「一本通 5.2 例 2」选课
// 树形背包: 虚根 0, f[u][j] = 在 u 的子树中选 j 门课(u 必选)的最大学分.
// 答案 f[0][N+1]. M,N <= 100.
#include <bits/stdc++.h>
using namespace std;

static const int NEG = INT_MIN / 4;
int M, K;                       // M 门课, 选 K 门
vector<int> child_[105];
int credit_[105];
vector<int> f_[105];            // f[u][j], j in [1..K+1]

void dfs(int u) {
    vector<int> &fu = f_[u];
    fu.assign(K + 2, NEG);
    fu[1] = credit_[u];         // 只选自己
    int sz = 1;
    for (int v : child_[u]) {
        dfs(v);
        vector<int> &fv = f_[v];
        int vsz = 0;
        for (int j = 1; j <= K + 1; ++j)
            if (fv[j] > NEG / 2) vsz = j;
        int nsz = min(K + 1, sz + vsz);
        vector<int> g(K + 2, NEG);
        for (int j = 1; j <= sz; ++j) {
            if (fu[j] <= NEG / 2) continue;
            for (int k = 0; k <= vsz; ++k) {          // k=0: 该子树一门不选
                if (k >= 1 && fv[k] <= NEG / 2) continue;
                int add = (k == 0 ? 0 : fv[k]);
                int nj = j + k;
                if (nj > K + 1) break;
                g[nj] = max(g[nj], fu[j] + add);
            }
        }
        fu.swap(g);
        sz = nsz;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    M = n; K = m;
    for (int i = 1; i <= M; ++i) {
        int p, c;
        cin >> p >> c;
        credit_[i] = c;
        child_[p].push_back(i);
    }
    credit_[0] = 0;
    dfs(0);
    int ans = f_[0][K + 1];
    if (ans <= NEG / 2) ans = 0;
    cout << ans << "\n";
    return 0;
}
