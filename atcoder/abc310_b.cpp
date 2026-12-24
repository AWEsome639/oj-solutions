#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> P(N), C(N);
    vector<vector<char>> has(N, vector<char>(M + 1, 0));
    for (int i = 0; i < N; ++i) {
        cin >> P[i] >> C[i];
        for (int j = 0; j < C[i]; ++j) { int f; cin >> f; has[i][f] = 1; }
    }
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (i == j) continue;
            if (P[i] < P[j]) continue;            // need P_i >= P_j
            bool contains = true;
            for (int f = 1; f <= M; ++f) if (has[i][f] && !has[j][f]) { contains = false; break; }
            if (!contains) continue;               // need funcs(j) superset of funcs(i)
            if (P[i] > P[j] || C[j] > C[i]) { cout << "Yes\n"; return 0; }
        }
    }
    cout << "No\n";
    return 0;
}
