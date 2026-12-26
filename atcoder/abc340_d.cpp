#include <bits/stdc++.h>
using namespace std;

// Dijkstra's algorithm to find the minimum time to reach stage N

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<long long> A(N), B(N), X(N);
    for (int i = 0; i < N - 1; ++i) {
        cin >> A[i] >> B[i] >> X[i];
        --X[i]; // convert to 0-based index
    }

    // min_time[i]: minimum time to be able to play stage i (0-based)
    vector<long long> min_time(N, LLONG_MAX);
    min_time[0] = 0;

    // priority_queue: (current_time, stage)
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    pq.emplace(0, 0);

    while (!pq.empty()) {
        auto [cur_time, u] = pq.top();
        pq.pop();
        if (cur_time > min_time[u]) continue;

        if (u < N - 1) {
            // Option 1: go to u+1
            if (min_time[u + 1] > cur_time + A[u]) {
                min_time[u + 1] = cur_time + A[u];
                pq.emplace(min_time[u + 1], u + 1);
            }
            // Option 2: go to X[u]
            if (min_time[X[u]] > cur_time + B[u]) {
                min_time[X[u]] = cur_time + B[u];
                pq.emplace(min_time[X[u]], X[u]);
            }
        }
    }

    cout << min_time[N - 1] << '\n';
    return 0;
}
