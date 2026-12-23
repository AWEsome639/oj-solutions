#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int M, N;
        cin >> M >> N;

        // Store A, B, C for all restaurants and time slots
        vector<vector<long long>> A(M, vector<long long>(N));
        vector<vector<long long>> B(M, vector<long long>(N));
        vector<vector<long long>> C(M, vector<long long>(N));

        for (int i = 0; i < M; ++i)
            for (int j = 0; j < N; ++j)
                cin >> A[i][j];

        for (int i = 0; i < M; ++i)
            for (int j = 0; j < N; ++j)
                cin >> B[i][j];

        for (int i = 0; i < M; ++i)
            for (int j = 0; j < N; ++j)
                cin >> C[i][j];

        // Each restaurant can independently pick its own best time slot:
        // served customers = min(waiters, customers), profit = served * price
        long long total = 0;
        for (int i = 0; i < M; ++i) {
            long long best = -1;
            for (int j = 0; j < N; ++j) {
                long long served = min(A[i][j], B[i][j]);
                long long profit = served * C[i][j];
                if (profit > best) best = profit;
            }
            total += best;
        }

        cout << total << "\n";
    }

    return 0;
}
