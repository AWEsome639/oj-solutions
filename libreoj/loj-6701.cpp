#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string L;
    cin >> L;
    int n = L.size();
    int P;
    cin >> P;
    vector<string> pat(P);
    for (int i = 0; i < P; ++i) cin >> pat[i];

    vector<vector<char>> can(n, vector<char>(n, 0));

    auto emptyCan = [&](int i, int j) { return i > j; };

    for (int len = 1; len <= n; ++len) {
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            bool ok = false;
            for (int k = i; k < j && !ok; ++k) {
                if ((i > k || can[i][k]) && (k + 1 > j || can[k + 1][j])) ok = true;
            }
            for (const string &p : pat) {
                if (ok) break;
                int lp = p.size();
                if (lp > len) continue;
                vector<vector<char>> A(lp, vector<char>(n, 0));
                for (int pos = i; pos <= j; ++pos) {
                    if (L[pos] == p[0] && (i > pos - 1 || can[i][pos - 1])) A[0][pos] = 1;
                }
                for (int t = 1; t < lp; ++t) {
                    for (int pos = i; pos <= j; ++pos) {
                        if (L[pos] != p[t]) continue;
                        for (int q = i; q < pos; ++q) {
                            if (A[t - 1][q] && (q + 1 > pos - 1 || can[q + 1][pos - 1])) {
                                A[t][pos] = 1;
                                break;
                            }
                        }
                    }
                }
                for (int q = i; q <= j; ++q) {
                    if (A[lp - 1][q] && (q + 1 > j || can[q + 1][j])) {
                        ok = true;
                        break;
                    }
                }
            }
            can[i][j] = ok;
        }
    }

    vector<vector<int>> rem(n, vector<int>(n, 0));
    for (int len = 1; len <= n; ++len) {
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            if (can[i][j]) { rem[i][j] = 0; continue; }
            int best = len;
            for (int k = i; k < j; ++k) {
                best = min(best, rem[i][k] + rem[k + 1][j]);
            }
            rem[i][j] = best;
        }
    }

    vector<int> best(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        best[i] = i;
        for (int k = 1; k <= i; ++k) {
            best[i] = min(best[i], best[k - 1] + rem[k - 1][i - 1]);
        }
    }
    cout << best[n] << "\n";
    return 0;
}
// Time: O(n^3*P), Memory: O(n^2)
