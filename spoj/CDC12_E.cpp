// CDC12_E - External Falling Objects
// Weighted shortest path on a grid.
// Moving to an adjacent cell costs 1 second; landing on a digit cell costs
// its digit value as the extra avoidance time. '.' / 'R' / 'D' have cost 0.
// Edge u->v weight = 1 + cost(v).
#include <cstdio>
#include <vector>
#include <queue>
#include <string>
using namespace std;

static const int INF = 1000000000;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;

    for (int tc = 1; tc <= T; ++tc) {
        int H, W;
        long long K;
        scanf("%d %d %lld", &H, &W, &K);

        vector<string> g(H);
        int sr = -1, sc = -1, dr = -1, dc = -1;
        for (int i = 0; i < H; ++i) {
            char buf[1005];
            scanf("%s", buf);
            g[i] = buf;
            for (int j = 0; j < W; ++j) {
                if (g[i][j] == 'R') { sr = i; sc = j; }
                else if (g[i][j] == 'D') { dr = i; dc = j; }
            }
        }

        vector<int> dist(H * W, INF);
        priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
        dist[sr * W + sc] = 0;
        pq.push(make_pair(0, sr * W + sc));

        int dx[4] = {-1, 1, 0, 0};
        int dy[4] = {0, 0, -1, 1};

        while (!pq.empty()) {
            pair<int,int> top = pq.top(); pq.pop();
            int d = top.first, id = top.second;
            if (d != dist[id]) continue;
            int r = id / W, c = id % W;
            if (r == dr && c == dc) break;
            for (int k = 0; k < 4; ++k) {
                int nr = r + dx[k], nc = c + dy[k];
                if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
                int nid = nr * W + nc;
                char x = g[nr][nc];
                int cost = (x >= '0' && x <= '9') ? (x - '0') : 0;
                int w = 1 + cost;
                if (d + w < dist[nid]) {
                    dist[nid] = d + w;
                    pq.push(make_pair(dist[nid], nid));
                }
            }
        }

        int best = dist[dr * W + dc];
        printf("Scenario #%d: ", tc);
        if (best < K) printf("%d\n", best);
        else printf("Ronny will be destroyed\n");
    }
    return 0;
}
