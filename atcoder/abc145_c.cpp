#include <bits/stdc++.h>
// Average path length for all permutations of N points

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<pair<int, int>> pts(N);
    for (int i = 0; i < N; ++i) {
        cin >> pts[i].first >> pts[i].second;
    }

    // Precompute distances
    vector<vector<double>> dist(N, vector<double>(N, 0.0));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            int dx = pts[i].first - pts[j].first;
            int dy = pts[i].second - pts[j].second;
            dist[i][j] = sqrt(dx * dx + dy * dy);
        }
    }

    vector<int> perm(N);
    for (int i = 0; i < N; ++i) perm[i] = i;

    double total = 0.0;
    long long cnt = 0;
    do {
        double len = 0.0;
        for (int i = 0; i < N - 1; ++i) {
            len += dist[perm[i]][perm[i + 1]];
        }
        total += len;
        ++cnt;
    } while (next_permutation(perm.begin(), perm.end()));

    cout << fixed << setprecision(10) << (total / cnt) << endl;
    return 0;
}
