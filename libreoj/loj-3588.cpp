#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, k, x;
    cin >> N >> M >> k >> x;

    vector<long long> h(N), d(N), G(N);
    long long hi = 0;
    for (int i = 0; i < N; ++i) {
        cin >> h[i] >> d[i];
        G[i] = h[i] + 1LL * M * d[i];
        hi = max(hi, G[i]);
    }

    long long cap = 1LL * k * M;
    auto check = [&](long long H) -> bool {
        long long need = 0;
        for (int i = 0; i < N; ++i) {
            if (G[i] > H) {
                need += (G[i] - H + x - 1) / x;
                if (need > cap) return false;
            }
        }
        return need <= cap;
    };

    long long lo = 0, ans = hi;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }

    cout << ans << '\n';
    return 0;
}
// Time: O(N log(max G)), Memory: O(N)
