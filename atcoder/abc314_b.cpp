#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> C(N);
    vector<vector<int>> bets(N);
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
        bets[i].resize(C[i]);
        for (int j = 0; j < C[i]; ++j) cin >> bets[i][j];
    }
    int X;
    cin >> X;
    int best = INT_MAX;
    for (int i = 0; i < N; ++i) {
        if (find(bets[i].begin(), bets[i].end(), X) != bets[i].end()) best = min(best, C[i]);
    }
    vector<int> ids;
    if (best != INT_MAX) {
        for (int i = 0; i < N; ++i) {
            if (C[i] == best && find(bets[i].begin(), bets[i].end(), X) != bets[i].end()) ids.push_back(i + 1);
        }
    }
    cout << ids.size() << "\n";
    for (int i = 0; i < (int)ids.size(); ++i) { if (i) cout << ' '; cout << ids[i]; }
    if (!ids.empty()) cout << "\n";
    return 0;
}
