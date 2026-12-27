#include <bits/stdc++.h>
using namespace std;

int main() {
    long long r;
    cin >> r;
    long long ans = 1;
    long long n = r;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            long long e = 0;
            while (n % p == 0) {
                n /= p;
                ++e;
            }
            if (p % 4 == 1) {
                ans *= (2 * e + 1);
            }
        }
    }
    if (n > 1) {
        if (n % 4 == 1) {
            ans *= 3; // 2*1+1
        }
    }
    cout << 4 * ans << "\n";
    return 0;
}
