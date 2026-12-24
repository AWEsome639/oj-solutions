#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long T;
    if (!(cin >> N >> T)) return 0;
    vector<long long> C(N), R(N);
    for (int i = 0; i < N; ++i) cin >> C[i];
    for (int i = 0; i < N; ++i) cin >> R[i];
    long long target = T;
    bool hasT = false;
    for (int i = 0; i < N; ++i) if (C[i] == T) hasT = true;
    if (!hasT) target = C[0];
    int winner = -1;
    long long bestRank = -1;
    for (int i = 0; i < N; ++i) {
        if (C[i] == target && R[i] > bestRank) { bestRank = R[i]; winner = i; }
    }
    cout << winner + 1 << "\n";
    return 0;
}
