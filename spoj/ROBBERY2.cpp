#include <bits/stdc++.h>
using namespace std;

static __int128 sumFull(long long m, long long k) {
    return (__int128)k * k * m * (m - 1) / 2
         + (__int128)m * k * (k + 1) / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long n, k;
        cin >> n >> k;

        long long lo = 0, hi = 1;
        while (sumFull(hi, k) <= n) {
            hi *= 2;
        }

        while (lo + 1 < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (sumFull(mid, k) <= n) {
                lo = mid;
            } else {
                hi = mid;
            }
        }

        long long m = lo;
        long long common = k * m * (m - 1) / 2;

        vector<long long> ans(k);
        for (long long i = 0; i < k; ++i) {
            ans[i] = common + m * (i + 1);
        }

        long long rem = n - (long long)sumFull(m, k);
        long long offset = m * k;

        for (long long i = 0; i < k && rem > 0; ++i) {
            long long take = offset + i + 1;
            if (take > rem) {
                take = rem;
            }
            ans[i] += take;
            rem -= take;
        }

        for (long long i = 0; i < k; ++i) {
            if (i > 0) {
                cout << ' ';
            }
            cout << ans[i];
        }
        cout << '\n';
    }

    return 0;
}
