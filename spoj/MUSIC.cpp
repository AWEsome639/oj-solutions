#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];

    vector<long long> P(N + 1, 0);
    for (int i = 0; i < N; ++i) P[i + 1] = P[i] + A[i];

    // Check feasibility
    vector<long long> internal(P.begin() + 1, P.end() - 1);
    int m = N - 1;
    if (m == 0) {
        // N=1, already perfect if A1>0? Actually P0<P1 required, so A1>0.
        if (P[1] > 0) cout << 0 << "\n";
        else cout << -1 << "\n";
        return 0;
    }

    // Check distinct and bounds
    vector<long long> sorted_internal = internal;
    sort(sorted_internal.begin(), sorted_internal.end());
    for (int i = 0; i < m; ++i) {
        if (i > 0 && sorted_internal[i] == sorted_internal[i - 1]) {
            cout << -1 << "\n";
            return 0;
        }
        if (sorted_internal[i] <= 0 || sorted_internal[i] >= P[N]) {
            cout << -1 << "\n";
            return 0;
        }
    }

    // Build permutation: rank of each internal prefix in sorted order
    unordered_map<long long, int> rank;
    for (int i = 0; i < m; ++i) rank[sorted_internal[i]] = i;

    vector<int> pi(m);
    for (int i = 0; i < m; ++i) pi[i] = rank[internal[i]];

    // Count cycles
    vector<bool> visited(m, false);
    int cycles = 0;
    for (int i = 0; i < m; ++i) {
        if (!visited[i]) {
            cycles++;
            int j = i;
            while (!visited[j]) {
                visited[j] = true;
                j = pi[j];
            }
        }
    }

    cout << m - cycles << "\n";
    return 0;
}
