#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<int> cnt(N, 0);
        bool ok = true;
        for (int i = 0; i < N; ++i) {
            int x;
            cin >> x;
            if (x < 0 || x >= N) ok = false;
            else cnt[x]++;
        }
        if (ok) {
            for (int k = 0; k < (N + 1) / 2; ++k) {
                int other = N - 1 - k;
                if (other == k) {
                    if (cnt[k] != 1) { ok = false; break; }
                } else {
                    if (cnt[k] + cnt[other] != 2) { ok = false; break; }
                }
            }
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}
