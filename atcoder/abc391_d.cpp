#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, W;
    if (!(cin >> N >> W)) return 0;

    vector<vector<pair<long long, int>>> cols(W + 1);
    for (int i = 1; i <= N; i++) {
        int x;
        long long y;
        cin >> x >> y;
        cols[x].push_back({y, i});
    }

    for (int c = 1; c <= W; c++) {
        sort(cols[c].begin(), cols[c].end());
    }

    int L = N;
    for (int c = 1; c <= W; c++) {
        L = min(L, (int)cols[c].size());
    }

    const long long INF = (1LL << 62);
    vector<long long> removal(N + 1, INF);

    for (int j = 0; j < L; j++) {
        long long t = 0;
        for (int c = 1; c <= W; c++) {
            t = max(t, cols[c][j].first);
        }
        for (int c = 1; c <= W; c++) {
            removal[cols[c][j].second] = t;
        }
    }

    int Q;
    cin >> Q;
    while (Q--) {
        long long T;
        int A;
        cin >> T >> A;
        cout << (removal[A] <= T ? "No\n" : "Yes\n");
    }

    return 0;
}
