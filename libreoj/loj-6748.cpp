#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(m);
    for (int i = 0; i < m; ++i) cin >> a[i];

    int evenCap = (n + 1) / 2;
    int oddCap = n / 2;

    for (int i = 0; i < m; ++i) {
        if (a[i] > evenCap) {
            cout << "No\n";
            return 0;
        }
    }

    vector<int> p(m, 0);
    for (int i = 0; i < m; ++i) {
        if (a[i] == evenCap) {
            p[i] = 0;
        } else if (i == 0) {
            p[i] = (a[i] <= oddCap) ? 1 : 0;
        } else {
            int opp = 1 - p[i - 1];
            int oppCap = (opp == 0) ? evenCap : oddCap;
            p[i] = (a[i] <= oppCap) ? opp : p[i - 1];
        }
    }

    for (int i = 1; i < m; ++i) {
        if (p[i] == p[i - 1]) {
            int cap = (p[i] == 0) ? evenCap : oddCap;
            if (a[i] + a[i - 1] > cap) {
                cout << "No\n";
                return 0;
            }
        }
    }

    vector<vector<int>> board(n, vector<int>(m, 0));
    vector<set<int>> occ(m);

    for (int i = 0; i < m; ++i) {
        int need = a[i];
        for (int r = 0; r < n && need > 0; ++r) {
            if (r % 2 != p[i]) continue;
            if (i > 0 && p[i] == p[i - 1] && occ[i - 1].count(r)) continue;
            board[r][i] = 1;
            occ[i].insert(r);
            --need;
        }
        if (need > 0) {
            cout << "No\n";
            return 0;
        }
    }

    cout << "Yes\n";
    for (int r = 0; r < n; ++r) {
        for (int i = 0; i < m; ++i) cout << board[r][i];
        cout << '\n';
    }
    return 0;
}
// Time: O(nm), Memory: O(nm)
