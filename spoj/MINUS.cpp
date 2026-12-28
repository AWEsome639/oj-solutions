#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> a;
vector<int> sgn;
vector<pair<int,int>> merges;

void emit_merges(int l, int r, int offset) {
    if (l == r) return;
    int mid = -1;
    for (int k = l + 1; k <= r; ++k) {
        if (k == r) {
            if (sgn[r] == -sgn[l]) {
                mid = k;
                break;
            }
        } else {
            if (sgn[k] == -sgn[l] && sgn[k+1] == sgn[l]) {
                mid = k;
                break;
            }
        }
    }
    // mid must be found
    emit_merges(l, mid - 1, offset);
    emit_merges(mid, r, offset + 1);
    merges.push_back({offset, offset + 1});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        a.resize(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        if (n == 1) {
            cout << "\n";
            continue;
        }
        int base = a[0] - a[1];
        int R = 0;
        for (int i = 2; i < n; ++i) R += a[i];
        int target = m - base;
        int need = (target + R) / 2;
        // DP subset sum for indices 2..n-1
        vector<vector<bool>> dp(n, vector<bool>(R + 1, false));
        dp[1][0] = true; // before index 2
        for (int i = 2; i < n; ++i) {
            for (int s = 0; s <= R; ++s) {
                if (dp[i-1][s]) {
                    dp[i][s] = true;
                    if (s + a[i] <= R) dp[i][s + a[i]] = true;
                }
            }
        }
        // reconstruct
        sgn.assign(n, -1);
        sgn[0] = 1;
        sgn[1] = -1;
        int cur = need;
        for (int i = n - 1; i >= 2; --i) {
            if (cur >= a[i] && dp[i-1][cur - a[i]]) {
                sgn[i] = 1;
                cur -= a[i];
            } else {
                sgn[i] = -1;
            }
        }
        merges.clear();
        emit_merges(0, n - 1, 0);
        for (auto &p : merges) {
            cout << p.first + 1 << "\n";
        }
        cout << "\n";
    }
    return 0;
}
