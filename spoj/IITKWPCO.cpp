#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        map<long long, long long> cnt;
        for (int i = 0; i < n; ++i) {
            long long x;
            cin >> x;
            cnt[x]++;
        }
        long long pairs = 0;
        for (auto &kv : cnt) {
            long long x = kv.first;
            while (kv.second > 0) {
                auto it = cnt.find(2 * x);
                if (it != cnt.end() && it->second > 0) {
                    ++pairs;
                    --kv.second;
                    --it->second;
                } else break;
            }
        }
        cout << pairs << '\n';
    }
    return 0;
}
