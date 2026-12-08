// loj-526 「LibreOJ β Round #4」子集
// 题意：n 个数，选出最大的子集使得任意两个 a_i,a_j 满足
//       gcd(a_i,a_j)*gcd(a_i+1,a_j+1) != 1。
// 关键观察：
//   * 两个偶数：gcd(a_i,a_j) >= 2，恒相容；
//   * 两个奇数：a_i+1,a_j+1 均为偶数，gcd >= 2，恒相容；
//   所以“不相容”只会发生在“偶-奇”之间 => 不相容图是二分图。
//   答案 = 不相容图的最大独立集 = n - 最小点覆盖 = n - 最大匹配 (König)。
//   一条不相容边：gcd(a_i,a_j)==1 且 gcd(a_i+1,a_j+1)==1。
// 复杂度 O(n^3)（n<=500，Kuhn）。
#include <cstdio>
#include <vector>
#include <cstdlib>
using namespace std;

typedef long long ll;

int n;
ll a[505];
int matchL[505], matchR[505];  // 左侧（偶数）点匹配、右侧（奇数）点匹配
char vis[505];
vector<int> adj[505];
int lcnt;  // 左侧点数（偶数的个数，索引 1..lcnt）

ll gcdll(ll x, ll y) {
    while (y) {
        ll t = x % y;
        x = y;
        y = t;
    }
    return x;
}

bool dfs(int u) {
    for (size_t k = 0; k < adj[u].size(); k++) {
        int v = adj[u][k];
        if (vis[v]) continue;
        vis[v] = 1;
        if (matchR[v] == 0 || dfs(matchR[v])) {
            matchR[v] = u;
            matchL[u] = v;
            return true;
        }
    }
    return false;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    // 左侧：偶数；右侧：奇数
    static int rightId[505];
    int rcnt = 0;
    lcnt = 0;
    for (int i = 1; i <= n; i++) {
        if (a[i] % 2 == 0) {
            ++lcnt;
        } else {
            rightId[i] = ++rcnt;
        }
    }
    // 建不相容边
    int li = 0;
    for (int i = 1; i <= n; i++) {
        if (a[i] % 2 != 0) continue;
        ++li;
        for (int j = 1; j <= n; j++) {
            if (a[j] % 2 == 0) continue;
            if (gcdll(a[i], a[j]) == 1 && gcdll(a[i] + 1, a[j] + 1) == 1)
                adj[li].push_back(rightId[j]);
        }
    }
    int matching = 0;
    for (int u = 1; u <= lcnt; u++) {
        for (int v = 1; v <= rcnt; v++) vis[v] = 0;
        if (dfs(u)) matching++;
    }
    printf("%d\n", n - matching);
    return 0;
}
