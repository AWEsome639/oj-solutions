#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> A(N), B(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> B[i];

    int M = 2 * N;

    // prefA[i][s] = number of seats <= s among first i guests of A
    vector<vector<int>> prefA(N + 1, vector<int>(M + 1, 0));
    for (int i = 0; i <= N; ++i) {
        for (int s = 0; s <= M; ++s) {
            if (i == 0) {
                prefA[i][s] = 0;
            } else {
                prefA[i][s] = prefA[i - 1][s];
                if (A[i - 1] <= s) prefA[i][s]++;
            }
        }
    }

    // prefB[j][s] = number of seats <= s among first j guests of B
    vector<vector<int>> prefB(N + 1, vector<int>(M + 1, 0));
    for (int j = 0; j <= N; ++j) {
        for (int s = 0; s <= M; ++s) {
            if (j == 0) {
                prefB[j][s] = 0;
            } else {
                prefB[j][s] = prefB[j - 1][s];
                if (B[j - 1] <= s) prefB[j][s]++;
            }
        }
    }

    auto occ = [&](int i, int j, int l, int r) -> int {
        if (l > r) return 0;
        int cntA = prefA[i][r] - (l > 0 ? prefA[i][l - 1] : 0);
        int cntB = prefB[j][r] - (l > 0 ? prefB[j][l - 1] : 0);
        return cntA + cntB;
    };

    vector<long long> prev(N + 1, INF), cur(N + 1, INF);
    prev[0] = 0;

    for (int i = 0; i <= N; ++i) {
        fill(cur.begin(), cur.end(), INF);
        for (int j = 0; j <= N; ++j) {
            if (i == 0 && j == 0) {
                cur[0] = 0;
                continue;
            }
            long long best = INF;

            // add from A (door 1)
            if (i > 0) {
                int p = A[i - 1];
                // state (i-1, j)
                int occ1 = occ(i - 1, j, 1, p - 1);
                int occ2 = occ(i - 1, j, p + 1, M);
                long long cost = min(occ1, occ2);
                if (prev[j] != INF) {
                    best = min(best, prev[j] + cost);
                }
            }

            // add from B (door 2)
            if (j > 0) {
                int p = B[j - 1];
                // state (i, j-1)
                long long cost;
                if (p <= N) {
                    int occ1 = occ(i, j - 1, p + 1, N);
                    int occ2 = occ(i, j - 1, N + 1, M) + occ(i, j - 1, 1, p - 1);
                    cost = min(occ1, occ2);
                } else {
                    int occ1 = occ(i, j - 1, N + 1, p - 1);
                    int occ2 = occ(i, j - 1, 1, N) + occ(i, j - 1, p + 1, M);
                    cost = min(occ1, occ2);
                }
                if (cur[j - 1] != INF) {
                    best = min(best, cur[j - 1] + cost);
                }
            }

            cur[j] = best;
        }
        prev.swap(cur);
    }

    cout << prev[N] << "\n";
    return 0;
}
