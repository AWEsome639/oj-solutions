#include <cstdio>
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;

int main() {
    long long b, n;
    while (scanf("%lld %lld", &b, &n) == 2) {
        if (b == 0 && n == 0) break;
        vector<pair<long long, long long>> res;
        long long N = 2 * n;
        long long den = n * n;
        for (long long m = 1; m <= N; ++m) {
            if (m == n) continue;
            long long num = b * m * (N - m);
            if (num % den != 0) continue;
            long long a = num / den;
            if (a < 0) continue;
            res.push_back(make_pair(a, m));
        }
        sort(res.begin(), res.end(),
             [](const pair<long long, long long>& x,
                const pair<long long, long long>& y) {
                 long long v = x.first * y.second - y.first * x.second;
                 if (v != 0) return v < 0;
                 return x.first < y.first;
             });
        for (size_t i = 0; i < res.size(); ++i) {
            if (i) putchar(' ');
            printf("%lld/%lld", res[i].first, res[i].second);
        }
        putchar('\n');
    }
    return 0;
}
