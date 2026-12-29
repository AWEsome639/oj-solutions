#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, k;
    cin >> n >> k;
    long long L = min(n, k);
    long long ans = n * k;
    long long l = 1;
    while (l <= L) {
        long long q = k / l;
        long long r = min(L, k / q);
        long long cnt = r - l + 1;
        long long sum_lr = (l + r) * cnt / 2;
        ans -= q * sum_lr;
        l = r + 1;
    }
    cout << ans << "\n";
    return 0;
}
