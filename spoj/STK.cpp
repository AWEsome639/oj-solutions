#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<long long> p(n);
        for (int i = 0; i < n; ++i) cin >> p[i];
        if (k >= n / 2) {
            long long profit = 0;
            for (int i = 1; i < n; ++i) if (p[i] > p[i - 1]) profit += p[i] - p[i - 1];
            cout << profit << '\n';
            continue;
        }
        const long long NEG = -(1LL << 60);
        vector<long long> local(k + 1, NEG), global(k + 1, 0);
        for (long long price : p) {
            for (int j = k; j >= 1; --j) {
                local[j] = max(local[j], global[j - 1] - price);
                global[j] = max(global[j], local[j] + price);
            }
        }
        cout << global[k] << '\n';
    }
    return 0;
}
