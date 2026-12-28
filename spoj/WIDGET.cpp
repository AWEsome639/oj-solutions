#include <bits/stdc++.h>
using namespace std;

int mod7(int x) {
    x %= 7;
    if (x < 0) x += 7;
    return x;
}

int inv7(int x) {
    x = mod7(x);
    static const int inv[7] = {0, 1, 4, 5, 2, 3, 6};
    return inv[x];
}

int dayIndex(const string& s) {
    if (s == "MON") return 0;
    if (s == "TUE") return 1;
    if (s == "WED") return 2;
    if (s == "THU") return 3;
    if (s == "FRI") return 4;
    if (s == "SAT") return 5;
    return 6; // SUN
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;

        vector<vector<int>> a(m, vector<int>(n + 1, 0));

        for (int i = 0; i < m; ++i) {
            int k;
            string s, e;
            cin >> k >> s >> e;
            int start = dayIndex(s);
            int end = dayIndex(e);
            int rhs = mod7(end - start + 1);

            vector<int> coef(n + 1, 0);
            for (int j = 0; j < k; ++j) {
                int t;
                cin >> t;
                coef[t] = mod7(coef[t] + 1);
            }

            for (int j = 1; j <= n; ++j) {
                a[i][j - 1] = coef[j];
            }
            a[i][n] = rhs;
        }

        int rank = 0;
        for (int col = 0; col < n; ++col) {
            int pivot = -1;
            for (int r = rank; r < m; ++r) {
                if (a[r][col] != 0) {
                    pivot = r;
                    break;
                }
            }
            if (pivot == -1) continue;

            swap(a[rank], a[pivot]);

            int inv = inv7(a[rank][col]);
            for (int j = col; j <= n; ++j) {
                a[rank][j] = mod7(a[rank][j] * inv);
            }

            for (int r = 0; r < m; ++r) {
                if (r != rank && a[r][col] != 0) {
                    int factor = a[r][col];
                    for (int j = col; j <= n; ++j) {
                        a[r][j] = mod7(a[r][j] - factor * a[rank][j]);
                    }
                }
            }

            ++rank;
        }

        bool inconsistent = false;
        for (int r = rank; r < m; ++r) {
            bool allZero = true;
            for (int c = 0; c < n; ++c) {
                if (a[r][c] != 0) {
                    allZero = false;
                    break;
                }
            }
            if (allZero && a[r][n] != 0) {
                inconsistent = true;
                break;
            }
        }

        if (inconsistent) {
            cout << "Inconsistent data.\n";
            continue;
        }

        if (rank < n) {
            cout << "Multiple solutions.\n";
            continue;
        }

        vector<int> ans(n);
        for (int i = 0; i < n; ++i) {
            int r = a[i][n];
            if (r < 3) r += 7;
            ans[i] = r;
        }

        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }

    return 0;
}
