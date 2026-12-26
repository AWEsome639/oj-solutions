#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> x(N), y(N), P(N);
    for (int i = 0; i < N; i++) {
        cin >> x[i] >> y[i] >> P[i];
    }

    // dist[i][j] = Manhattan distance between i and j
    vector<vector<long long>> dist(N, vector<long long>(N));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            dist[i][j] = abs(x[i] - x[j]) + abs(y[i] - y[j]);
        }
    }

    // For a given S, check if there exists a starting node from which all nodes are reachable.
    // Edge i->j exists iff P[i] * S >= dist[i][j].
    // We need to find if some node can reach all others (i.e., its reachable set is all N nodes).
    // Use BFS/DFS from each node, or better: compute transitive closure via Floyd-Warshall on reachability.

    // Binary search on S (answer).
    // S can be 0 up to some large value. Max needed: when P[i]=1 and dist up to 4e9, S up to 4e9.
    // But we can bound: max over i,j of ceil(dist[i][j] / P[i]) is an upper bound for S if we only need one hop,
    // but with multi-hop it could be less. However, worst case S could be up to 4e9.
    // Use binary search on S from 0 to 4e9 (or 2e9+something). Actually dist up to 4e9, P min 1, so S up to 4e9.

    // But N is only 200, so we can do Floyd-Warshall for each S in binary search.
    // Complexity: O(log(maxS) * N^3) = O(32 * 200^3) = 32 * 8e6 = 256e6, acceptable.

    // However, we can optimize: instead of binary search, we can consider all candidate S values.
    // Candidate S values are those where some edge appears: S = ceil(dist[i][j] / P[i]) for some i,j.
    // There are N^2 such values. We can sort them and binary search, or just iterate over sorted unique candidates.

    // Let's collect all candidate S values.
    vector<long long> candidates;
    candidates.push_back(0);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            // Need P[i] * S >= dist[i][j] => S >= ceil(dist[i][j] / P[i])
            long long d = dist[i][j];
            long long p = P[i];
            // ceil(d / p) = (d + p - 1) / p
            long long s_needed = (d + p - 1) / p;
            candidates.push_back(s_needed);
        }
    }
    sort(candidates.begin(), candidates.end());
    candidates.erase(unique(candidates.begin(), candidates.end()), candidates.end());

    // Now binary search on index in candidates, or just iterate from smallest to largest until we find one that works.
    // Since we want minimum S, we can iterate in increasing order and return first that works.
    // But candidates size is up to N^2 = 40000, and for each we do O(N^3) = 8e6, total 40000*8e6 = 320e9 too slow.
    // So we must binary search on the candidate list.

    // Binary search on candidates: find smallest candidate S such that condition holds.
    int lo = 0, hi = (int)candidates.size() - 1;
    int ans_idx = hi;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        long long S = candidates[mid];

        // Build reachability matrix: reach[i][j] = true if i can reach j in one jump.
        vector<vector<bool>> reach(N, vector<bool>(N, false));
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (i == j) {
                    reach[i][j] = true;
                } else {
                    // Check P[i] * S >= dist[i][j]
                    // Avoid overflow: P[i] up to 1e9, S up to 4e9, product up to 4e18 which fits in long long (max 9e18).
                    if (P[i] * S >= dist[i][j]) {
                        reach[i][j] = true;
                    }
                }
            }
        }

        // Floyd-Warshall for transitive closure.
        for (int k = 0; k < N; k++) {
            for (int i = 0; i < N; i++) {
                if (!reach[i][k]) continue;
                for (int j = 0; j < N; j++) {
                    if (reach[k][j]) {
                        reach[i][j] = true;
                    }
                }
            }
        }

        // Check if there exists i such that reach[i][j] is true for all j.
        bool ok = false;
        for (int i = 0; i < N; i++) {
            bool all = true;
            for (int j = 0; j < N; j++) {
                if (!reach[i][j]) {
                    all = false;
                    break;
                }
            }
            if (all) {
                ok = true;
                break;
            }
        }

        if (ok) {
            ans_idx = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }

    cout << candidates[ans_idx] << endl;

    return 0;
}
