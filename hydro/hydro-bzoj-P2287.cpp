#include <bits/stdc++.h>
using namespace std;

// Unbounded knapsack DP, with exclusion per item
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<int> w(n);
    for (int &x : w) cin >> x;

    // f[x]: number of ways to fill x using all items (unbounded)
    vector<int> f(m + 1, 0);
    f[0] = 1;
    for (int i = 0; i < n; ++i) {
        int wi = w[i];
        for (int x = m; x >= wi; --x) {
            f[x] = (f[x] + f[x - wi]) % 10;
        }
    }

    // For each item i, compute g[x]: number of ways to fill x without item i
    for (int i = 0; i < n; ++i) {
        vector<int> g(m + 1, 0);
        g[0] = 1;
        int wi = w[i];
        for (int x = 1; x <= m; ++x) {
            // g[x] = f[x] - (x >= wi ? g[x - wi] : 0)
            int val = f[x];
            if (x >= wi) val = (val - g[x - wi] + 10) % 10;
            g[x] = val;
        }
        // Output last digit of g[1..m]
        for (int x = 1; x <= m; ++x) cout << g[x];
        cout << '\n';
    }
    return 0;
}
