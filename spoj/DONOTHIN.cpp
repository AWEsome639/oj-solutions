#include <bits/stdc++.h>
using namespace std;

// DONOTHIN - Watching TV series

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == -1 && M == -1) break;
        vector<int> C(N);
        for (int i = 0; i < N; ++i) cin >> C[i];
        long long total = 0;
        for (int i = 0; i < N; ++i) {
            // Each C[i] is watched (N - i) times
            total += 1LL * C[i] * (N - i);
        }
        cout << total * M << '\n';
    }
    return 0;
}
