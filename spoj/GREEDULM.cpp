#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n && n != 0) {
        vector<long long> p(n + 1), q(n + 1);
        for (int i = 1; i <= n; ++i) cin >> p[i];
        for (int i = 0; i <= n; ++i) cin >> q[i];
        
        vector<long long> preP(n + 1, 0), preQ(n + 1, 0);
        for (int i = 1; i <= n; ++i) preP[i] = preP[i - 1] + p[i];
        for (int i = 0; i <= n; ++i) preQ[i] = (i == 0 ? q[0] : preQ[i - 1] + q[i]);
        
        vector<vector<long long>> C(n + 2, vector<long long>(n + 2, 0));
        
        for (int len = 1; len <= n; ++len) {
            for (int i = 1; i + len - 1 <= n; ++i) {
                int j = i + len - 1;
                long long W = (preP[j] - preP[i - 1]) + (preQ[j] - (i >= 2 ? preQ[i - 2] : 0));
                long long best = LLONG_MAX;
                for (int k = i; k <= j; ++k) {
                    long long left = (k > i) ? C[i][k - 1] : 0;
                    long long right = (k < j) ? C[k + 1][j] : 0;
                    best = min(best, left + right);
                }
                C[i][j] = W + best;
            }
        }
        cout << C[1][n] << "\n";
    }
    return 0;
}
