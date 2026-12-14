#include <bits/stdc++.h>
using namespace std;

static long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    long long N;
    scanf("%lld", &N);
    vector<long long> divs;
    for (long long d = 1; d * d <= N; ++d) {
        if (N % d == 0) {
            divs.push_back(d);
            if (d * d != N) divs.push_back(N / d);
        }
    }
    vector<array<long long, 3>> ans;
    for (size_t i = 0; i < divs.size(); ++i) {
        long long P0 = divs[i];
        if (P0 % 2 != 0) continue;
        long long q = P0 / 2;
        for (long long d = 1; d * d <= q; ++d) {
            if (q % d != 0) continue;
            long long m = d, t = q / d;
            if (!(m < t && t < 2 * m)) continue;
            if (gcdll(m, t) != 1) continue;
            if (((m + t) & 1) == 0) continue;
            long long n = t - m;
            long long a0 = m * m - n * n;
            long long b0 = 2 * m * n;
            long long c0 = m * m + n * n;
            if (a0 > b0) swap(a0, b0);
            long long k = N / P0;
            ans.push_back({k * a0, k * b0, k * c0});
        }
    }
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());
    for (size_t i = 0; i < ans.size(); ++i)
        printf("%lld %lld %lld\n", ans[i][0], ans[i][1], ans[i][2]);
    return 0;
}
// Time: O(sqrt(N) + tau(N) * sqrt(tau-scope)), Memory: O(tau(N))
