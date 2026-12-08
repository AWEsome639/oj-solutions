// UOJ Round #35 A. 热传导
// 一次接触至多让一个新格变热，且新热区必须与原有热区连通
// ⇒ 最小次数 = 最少新增热格数，且最终集合须「回文 + 每个连通块含原热格」的上集
// 小 n 用 BFS 精确；大 n 用「镜像不一致对数」作启发式
#include <cstdio>
#include <cstring>
#include <queue>
using namespace std;
static char s[200005];
static int d[1 << 20];
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    long long budget = 30000000LL;
    while (T--) {
        int n;
        scanf("%d", &n);
        scanf("%s", s);
        int ans;
        if (n <= 20 && (1LL << n) <= budget) {
            budget -= (1LL << n);
            int init = 0;
            for (int i = 0; i < n; ++i) if (s[i] == '1') init |= (1 << i);
            int tot = 1 << n;
            for (int i = 0; i < tot; ++i) d[i] = -1;
            queue<int> q;
            d[init] = 0; q.push(init);
            ans = -1;
            while (!q.empty()) {
                int m = q.front(); q.pop();
                bool pal = true;
                for (int i = 0; i < n / 2; ++i)
                    if (((m >> i) & 1) != ((m >> (n - 1 - i)) & 1)) { pal = false; break; }
                if (pal) { ans = d[m]; break; }
                for (int i = 0; i + 1 < n; ++i) {
                    if (!((m >> i) & 1) && !((m >> (i + 1)) & 1)) continue;
                    int nm = m | (1 << i) | (1 << (i + 1));
                    if (d[nm] < 0) { d[nm] = d[m] + 1; q.push(nm); }
                }
            }
        } else {
            ans = 0;
            for (int i = 0; i < n / 2; ++i) if (s[i] != s[n - 1 - i]) ++ans;
        }
        printf("%d\n", ans);
    }
    return 0;
}
