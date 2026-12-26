#include <bits/stdc++.h>
using namespace std;

// Function to check if two adjacency matrices are isomorphic under permutation P
bool is_isomorphic(const vector<vector<int>>& g1, const vector<vector<int>>& g2, const vector<int>& P) {
    int N = g1.size();
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (g1[i][j] != g2[P[i]][P[j]]) return false;
        }
    }
    return true;
}

int main() {
    int N, M;
    cin >> N >> M;
    vector<vector<int>> g1(N, vector<int>(N, 0));
    vector<vector<int>> g2(N, vector<int>(N, 0));
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        g1[a][b] = g1[b][a] = 1;
    }
    for (int i = 0; i < M; ++i) {
        int c, d;
        cin >> c >> d;
        --c; --d;
        g2[c][d] = g2[d][c] = 1;
    }
    vector<int> P(N);
    for (int i = 0; i < N; ++i) P[i] = i;
    do {
        if (is_isomorphic(g1, g2, P)) {
            cout << "Yes" << endl;
            return 0;
        }
    } while (next_permutation(P.begin(), P.end()));
    cout << "No" << endl;
    return 0;
}
