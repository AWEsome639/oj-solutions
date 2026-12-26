#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    long long sx, sy, tx, ty;
    cin >> sx >> sy >> tx >> ty;

    vector<long long> x(N), y(N), r(N);
    for (int i = 0; i < N; ++i) {
        cin >> x[i] >> y[i] >> r[i];
    }

    // Find circles containing start and target on their circumference
    vector<int> start_circles, target_circles;
    for (int i = 0; i < N; ++i) {
        long long dx = sx - x[i], dy = sy - y[i];
        if ((__int128)dx * dx + (__int128)dy * dy == (__int128)r[i] * r[i]) {
            start_circles.push_back(i);
        }
        dx = tx - x[i], dy = ty - y[i];
        if ((__int128)dx * dx + (__int128)dy * dy == (__int128)r[i] * r[i]) {
            target_circles.push_back(i);
        }
    }

    // Build graph: two circles are connected if they intersect or touch
    vector<vector<int>> adj(N);
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            long long dx = x[i] - x[j], dy = y[i] - y[j];
            __int128 d2 = (__int128)dx * dx + (__int128)dy * dy;
            long long sum = r[i] + r[j];
            long long diff = r[i] - r[j];
            if (d2 <= (__int128)sum * sum && d2 >= (__int128)diff * diff) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }

    // BFS from any start circle to any target circle
    vector<bool> visited(N, false);
    queue<int> q;
    for (int c : start_circles) {
        if (!visited[c]) {
            visited[c] = true;
            q.push(c);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }

    for (int c : target_circles) {
        if (visited[c]) {
            cout << "Yes\n";
            return 0;
        }
    }

    cout << "No\n";
    return 0;
}
