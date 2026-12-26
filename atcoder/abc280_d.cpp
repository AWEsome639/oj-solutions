#include <bits/stdc++.h>
using namespace std;

int main() {
    long long K;
    cin >> K;
    long long ans = 0;
    long long k = K;
    for (long long p = 2; p * p <= k; ++p) {
        if (k % p == 0) {
            long long cnt = 0;
            while (k % p == 0) {
                k /= p;
                ++cnt;
            }
            // find minimal n such that n! contains p^cnt
            long long need = 0;
            long long n = 0;
            while (need < cnt) {
                n += p;
                long long t = n;
                while (t % p == 0) {
                    t /= p;
                    ++need;
                }
            }
            if (n > ans) ans = n;
        }
    }
    if (k > 1) {
        // k is a prime > sqrt(original K), so need n = k
        if (k > ans) ans = k;
    }
    cout << ans << endl;
    return 0;
}
