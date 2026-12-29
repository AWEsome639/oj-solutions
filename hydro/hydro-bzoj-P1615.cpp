#include <bits/stdc++.h>
using namespace std;

struct Gear {
    long long x, y, r;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long Xt, Yt;
    cin >> N >> Xt >> Yt;

    vector<Gear> gears(N);
    int driverIdx = -1, targetIdx = -1;

    for (int i = 0; i < N; ++i) {
        cin >> gears[i].x >> gears[i].y >> gears[i].r;
        if (gears[i].x == 0 && gears[i].y == 0) driverIdx = i;
        if (gears[i].x == Xt && gears[i].y == Yt) targetIdx = i;
    }

    vector<vector<int>> adj(N);
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            long long dx = gears[i].x - gears[j].x;
            long long dy = gears[i].y - gears[j].y;
            long long dist2 = dx * dx + dy * dy;
            long long sumR = gears[i].r + gears[j].r;
            if (dist2 == sumR * sumR) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }

    vector<int> parent(N, -1);
    vector<bool> visited(N, false);
    queue<int> q;
    q.push(driverIdx);
    visited[driverIdx] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == targetIdx) break;
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
            }
        }
    }

    vector<int> path;
    int cur = targetIdx;
    while (cur != -1) {
        path.push_back(cur);
        cur = parent[cur];
    }
    reverse(path.begin(), path.end());

    long double sum = 0.0L;
    long double Rdriver = (long double)gears[driverIdx].r;
    for (int idx : path) {
        long double speed = 10000.0L * Rdriver / (long double)gears[idx].r;
        sum += speed;
    }

    long long ans = (long long)(sum + 1e-9L);
    cout << ans << '\n';

    return 0;
}
