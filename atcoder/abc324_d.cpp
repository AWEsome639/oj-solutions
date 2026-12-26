#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    int target[10] = {};
    for (char c : S) ++target[c - '0'];
    long long limit = 1;
    for (int i = 0; i < N; ++i) limit *= 10;
    int ans = 0;
    // Every permuted value is in [0, 10^N). Enumerate all squares in that range
    // and compare digit multisets after padding to exactly N digits with zeros.
    for (long long r = 0; r * r < limit; ++r) {
        long long x = r * r;
        int cnt[10] = {};
        for (int i = 0; i < N; ++i) {
            ++cnt[x % 10];
            x /= 10;
        }
        bool ok = true;
        for (int d = 0; d < 10; ++d) {
            if (cnt[d] != target[d]) {
                ok = false;
                break;
            }
        }
        if (ok) ++ans;
    }
    cout << ans << '\n';
    return 0;
}
