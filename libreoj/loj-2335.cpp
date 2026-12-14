#include <bits/stdc++.h>
using namespace std;

// JOI 2017 Final T4 Soccer.
// Three layers per grid cell:
//   0: ball controlled at this cell
//   1: ball traveling horizontally after a kick
//   2: ball traveling vertically after a kick
// Kick: fixed fee B to enter flight layer, A per meter inside flight layer,
// landing adds C * nearest-player walking distance.
// Dribble: controlled neighbor edge cost C.

int H, W;
long long A, B, C;
int V;
int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, -1, 1};

inline int id(int layer, int r, int c) {
    return layer * V + r * (W + 1) + c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if(!(cin >> H >> W)) return 0;
    if(!(cin >> A >> B >> C)) return 0;
    int N;
    if(!(cin >> N)) return 0;
    vector<int> sr(N), sc(N);
    queue<int> bfsq;
    vector<int> distP(H * (W + 1) + W + 1, -1);
    for (int i = 0; i < N; ++i) {
        cin >> sr[i] >> sc[i];
        int cell = sr[i] * (W + 1) + sc[i];
        if (distP[cell] == -1) {
            distP[cell] = 0;
            bfsq.push(cell);
        }
    }
    // Multi-source BFS: minimum steps from any initial player.
    while (!bfsq.empty()) {
        int u = bfsq.front(); bfsq.pop();
        int r = u / (W + 1), c = u % (W + 1);
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr > H || nc < 0 || nc > W) continue;
            int v = nr * (W + 1) + nc;
            if (distP[v] == -1) {
                distP[v] = distP[u] + 1;
                bfsq.push(v);
            }
        }
    }

    V = (H + 1) * (W + 1);
    int total = 3 * V;
    const long long INF = (long long)4e18;
    vector<long long> dist(total, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long,int>>> pq;

    int start = id(0, sr[0], sc[0]);
    dist[start] = 0;
    pq.push({0, start});

    auto relax = [&](int node, long long nd) {
        if (nd < dist[node]) {
            dist[node] = nd;
            pq.push({nd, node});
        }
    };

    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d != dist[u]) continue;
        int layer = u / V;
        int cell = u % V;
        int r = cell / (W + 1), c = cell % (W + 1);

        if (layer == 0) {
            // Dribble to adjacent controlled cell.
            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr > H || nc < 0 || nc > W) continue;
                relax(id(0, nr, nc), d + C);
            }
            // Start a horizontal / vertical kick, pay fixed fee B.
            relax(id(1, r, c), d + B);
            relax(id(2, r, c), d + B);
        } else if (layer == 1) {
            // Travel one meter horizontally, cost A.
            if (c - 1 >= 0) relax(id(1, r, c - 1), d + A);
            if (c + 1 <= W) relax(id(1, r, c + 1), d + A);
            // Land: nearest player walks to this cell.
            relax(id(0, r, c), d + C * (long long)distP[cell]);
        } else {
            // Travel one meter vertically, cost A.
            if (r - 1 >= 0) relax(id(2, r - 1, c), d + A);
            if (r + 1 <= H) relax(id(2, r + 1, c), d + A);
            relax(id(0, r, c), d + C * (long long)distP[cell]);
        }
    }

    int target = id(0, sr[N - 1], sc[N - 1]);
    cout << dist[target] << "\n";
    return 0;
}
