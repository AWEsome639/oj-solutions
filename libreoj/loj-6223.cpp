// LOJ #6223 「网络流 24 题」汽车加油行驶问题
//
// 做法：分层图最短路（Dijkstra）。
//   状态 (x, y, f)：车停在交叉点 (x,y)，油箱里还剩 f 条边可走（0 <= f <= K）。
//   边权（费用）：
//     1) 走一步到相邻点 (nx,ny)：f >= 1 才可走；若 nx<x 或 ny<y 付 B，否则 0。
//        - 若 (nx,ny) 有油库：规则强制加满，付 A，油量变 K。
//        - 否则油量变 f-1；若 f-1 == 0，还可以就地新建油库，付 C+A，油量变 K。
//     2) 起点满油，dist[1][1][K] = 0；答案 = min_f dist[N][N][f]。
//
// 为什么"只在油量归零时才新建油库"不丢最优解：
//   设某最优方案在点 u 以剩余油量 f>0 建了油库，此后到下一次补油点 v 的距离为 L (<= K)。
//   · 若 L <= f：本次建库整个多余，删掉它费用更小，矛盾。
//   · 若 L > f：沿原路线从 u 走 f 步到达 w（恰好油尽、且 w 不是油库，因为 v 才是首个补油点），
//     改为在 w 建库：费用同为 C+A，w 满油后剩余 L-f <= K-1 步可达 v，方案仍合法。
//   故第一个"以正油量建库"的动作总可以右移且费用不增，反复右移必终止 ⇒ 存在只在油尽时建库的最优解。
//
// 复杂度：状态 O(N^2 * K)，转移 O(4)，Dijkstra 堆优化 O(N^2*K*log(N^2*K))。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int MAXN = 105;
static const int MAXK = 12; // K <= 10

int n, K;
ll A, B, C;
int oil[MAXN][MAXN];
static ll dist_[MAXN][MAXN][MAXK];
static bool done_[MAXN][MAXN][MAXK];

struct Node {
    ll d;
    int x, y, f;
    bool operator<(const Node &o) const { return d > o.d; }
};

int main() {
    if (scanf("%d %d %lld %lld %lld", &n, &K, &A, &B, &C) != 5) return 0;
    if (n < 2 || n > MAXN - 2 || K < 2 || K > 10) return 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (scanf("%d", &oil[i][j]) != 1) return 0;

    const ll INF = (ll)4e18;
    for (int i = 0; i <= n + 1; ++i)
        for (int j = 0; j <= n + 1; ++j)
            for (int f = 0; f <= K; ++f) { dist_[i][j][f] = INF; done_[i][j][f] = false; }

    priority_queue<Node> pq;
    dist_[1][1][K] = 0;
    pq.push(Node{0, 1, 1, K});

    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        if (done_[cur.x][cur.y][cur.f]) continue;
        done_[cur.x][cur.y][cur.f] = true;
        if (cur.f == 0) continue; // 没油且不在油库，只能靠"到达即建库"的转移产生状态

        for (int k = 0; k < 4; ++k) {
            int nx = cur.x + dx[k], ny = cur.y + dy[k];
            if (nx < 1 || nx > n || ny < 1 || ny > n) continue;
            ll w = (nx < cur.x || ny < cur.y) ? B : 0; // X 或 Y 坐标减小 ⇒ 付 B
            ll base = cur.d + w;
            if (oil[nx][ny] == 1) {
                // 遇油库必须加满并付 A
                ll nd = base + A;
                if (nd < dist_[nx][ny][K]) {
                    dist_[nx][ny][K] = nd;
                    pq.push(Node{nd, nx, ny, K});
                }
            } else {
                int nf = cur.f - 1;
                if (base < dist_[nx][ny][nf]) {
                    dist_[nx][ny][nf] = base;
                    pq.push(Node{base, nx, ny, nf});
                }
                if (nf == 0) {
                    // 油尽：就地新建油库（付 C），随即加满（付 A）
                    ll nd = base + C + A;
                    if (nd < dist_[nx][ny][K]) {
                        dist_[nx][ny][K] = nd;
                        pq.push(Node{nd, nx, ny, K});
                    }
                }
            }
        }
    }

    ll ans = INF;
    for (int f = 0; f <= K; ++f) ans = min(ans, dist_[n][n][f]);
    printf("%lld\n", ans);
    return 0;
}
