#include <bits/stdc++.h>
using namespace std;

// LOTR1 - maximum people escaping on ship

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long W;
        cin >> n >> W;
        vector<long long> w(n);
        for (int i = 0; i < n; ++i) {
            cin >> w[i];
        }
        sort(w.begin(), w.end());
        long long sum = 0;
        int cnt = 0;
        for (int i = 0; i < n; ++i) {
            if (sum + w[i] <= W) {
                sum += w[i];
                ++cnt;
            } else {
                break;
            }
        }
        cout << cnt << '\n';
    }
    return 0;
}
