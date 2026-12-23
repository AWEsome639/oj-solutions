#include <bits/stdc++.h>
using namespace std;

long long isqrt_floor(long long x) {
    long long r = (long long)sqrtl((long double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXS = 100000;

    vector<int> spf(MAXS + 1);
    for (int i = 1; i <= MAXS; ++i) spf[i] = i;
    for (int i = 2; 1LL * i * i <= MAXS; ++i) {
        if (spf[i] == i) {
            for (long long j = 1LL * i * i; j <= MAXS; j += i) {
                if (spf[(int)j] == (int)j) spf[(int)j] = i;
            }
        }
    }

    vector<vector<int>> pos(10000);

    for (int s = 1; s <= MAXS; ++s) {
        int x = s;
        int divisors = 1;

        while (x > 1) {
            int p = spf[x];
            int cnt = 0;
            while (x % p == 0) {
                x /= p;
                ++cnt;
            }
            divisors *= (2 * cnt + 1);
        }

        if (divisors < 10000) {
            pos[divisors].push_back(s);
        }
    }

    int C;
    if (!(cin >> C)) return 0;

    while (C--) {
        int K;
        long long low, high;
        cin >> K >> low >> high;

        if (K <= 0 || K >= 10000) {
            cout << 0 << '\n';
            continue;
        }

        long long left = isqrt_floor(low);
        if (left * left < low) ++left;

        long long right = isqrt_floor(high);

        const vector<int>& v = pos[K];
        int ans = (int)(upper_bound(v.begin(), v.end(), (int)right) -
                        lower_bound(v.begin(), v.end(), (int)left));

        cout << ans << '\n';
    }

    return 0;
}
