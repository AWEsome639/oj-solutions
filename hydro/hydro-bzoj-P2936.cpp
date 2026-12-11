// Hydro bzoj-P2936 / BZOJ 2936 / Luogu P5930 [POI1999] Water (rainfall).
//
// Problem: an n*m grid of square plots, plot (i,j) has height h[i][j].
// After heavy rain, water is trapped in the low parts; water may flow to a
// 4-adjacent plot or leave the grid from any border plot.  Print the maximum
// total volume (in cubic inches) of water that stays on the land.
//
// Idea (minimax distance to the border, "trapping rain water II"):
//   For a plot v let level(v) be the minimum over all paths v -> border of
//   the maximum height on that path.  Water can raise a plot up to level(v)
//   and not higher, so the answer is sum_v (level(v) - h[v]).
//   level(v) is a shortest-path (minimax) value: start every border plot with
//   level = h, then run Dijkstra with key level(u) and relaxation
//       level(v) = max(level(u), h[v]).
//   A min-heap over pairs (level, cell) does this in O(n*m*log(n*m)).
//
//   Correctness of the relaxation: any path from v to the border enters v from
//   a neighbour u, so level(v) = max(h[v], min_u level(u)) and level(border)=h.
//   Dijkstra pops cells in nondecreasing key order, hence the first time an
//   unvisited cell is reached its key is already the minimum possible one.
//
// Constraints: 1 <= n,m <= 100, 1 <= h <= 10^4.  Answer <= 100*100*10^4 = 1e8,
// but long long is used for safety.
//
// C++14, scanf/printf only, no hand-written fread.
#include <cstdio>
#include <queue>
#include <vector>
#include <utility>

using namespace std;

static const int MAXN = 105;

int h[MAXN][MAXN];
int levelOf[MAXN][MAXN];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (scanf("%d", &h[i][j]) != 1) return 0;
            levelOf[i][j] = -1;
        }
    }

    typedef pair<int, int> Node;  // (water level, i*m+j)
    priority_queue<Node, vector<Node>, greater<Node> > pq;

    // Every border plot drains freely: its water level equals its own height.
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
                levelOf[i][j] = h[i][j];
                pq.push(Node(h[i][j], i * m + j));
            }
        }
    }

    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    long long ans = 0;

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        int cell = cur.second;
        int x = cell / m;
        int y = cell % m;
        if (cur.first != levelOf[x][y]) continue;  // stale entry (defensive)
        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (levelOf[nx][ny] != -1) continue;   // first reach is optimal
            int nl = cur.first > h[nx][ny] ? cur.first : h[nx][ny];
            levelOf[nx][ny] = nl;
            ans += (long long)nl - h[nx][ny];
            pq.push(Node(nl, nx * m + ny));
        }
    }

    printf("%lld\n", ans);
    return 0;
}
