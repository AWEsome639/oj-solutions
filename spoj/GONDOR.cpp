#include <bits/stdc++.h>
using namespace std;

// Structure to store spark information
struct Spark {
    int x, y, s;
    vector<int> instr;
};

int main() {
    int N;
    cin >> N;
    vector<Spark> sparks(N + 1); // 1-based indexing
    for (int i = 1; i <= N; ++i) {
        int x, y, s;
        cin >> x >> y >> s;
        sparks[i].x = x;
        sparks[i].y = y;
        sparks[i].s = s;
        sparks[i].instr.resize(N - 1);
        for (int j = 0; j < N - 1; ++j) {
            cin >> sparks[i].instr[j];
        }
    }

    vector<double> dist(N + 1, 1e18); // Lighting times
    vector<bool> lit(N + 1, false);   // Whether spark is lit
    dist[1] = 0.0;

    // Min-heap: (time, spark index)
    typedef pair<double, int> PDI;
    priority_queue<PDI, vector<PDI>, greater<PDI>> pq;
    pq.emplace(0.0, 1);

    while (!pq.empty()) {
        double t = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (lit[u]) continue;
        lit[u] = true;
        int arrows = 0;
        for (int v : sparks[u].instr) {
            if (lit[v]) continue;
            double dx = sparks[u].x - sparks[v].x;
            double dy = sparks[u].y - sparks[v].y;
            double cand = t + sqrt(dx * dx + dy * dy);
            if (cand < dist[v]) {
                dist[v] = cand;
                pq.emplace(cand, v);
            }
            ++arrows;
            if (arrows == sparks[u].s) break;
        }
    }

    cout << fixed << setprecision(6);
    for (int i = 1; i <= N; ++i) {
        cout << dist[i] << '\n';
    }
    return 0;
}
