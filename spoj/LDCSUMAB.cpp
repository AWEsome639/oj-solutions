#include <bits/stdc++.h>
using namespace std;

// ASCII only comments

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        long long k;
        scanf("%lld", &k);

        // Find minimal n such that n*(n+1)/2 >= k
        // n^2 + n - 2k >= 0
        // n = ceil((-1 + sqrt(1 + 8k))/2)
        long long left = 1, right = 2e9, n = 1;
        while (left <= right) {
            long long mid = (left + right) / 2;
            long long cnt = mid * (mid + 1) / 2;
            if (cnt >= k) {
                n = mid;
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }
        // cumulative count before n: (n-1)*n/2
        long long prev = (n - 1) * n / 2;
        long long offset = k - prev; // 1-based
        long long m = offset - 1;
        printf("%lld %lld\n", m, n);
    }
    return 0;
}
