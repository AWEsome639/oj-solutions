#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    int limit = (int)sqrtl((long double)N) + 10;
    vector<bool> isPrime(limit + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; (long long)i * i <= limit; ++i) {
        if (!isPrime[i]) continue;
        for (long long j = 1LL * i * i; j <= limit; j += i) isPrime[(int)j] = false;
    }
    vector<int> primes;
    for (int i = 2; i <= limit; ++i)
        if (isPrime[i]) primes.push_back(i);
    int P = (int)primes.size();
    long long ans = 0;
    for (int i = 0; i < P; ++i) {
        long long a = primes[i], a2 = a * a;
        if (a2 > N) break;
        for (int j = i + 1; j < P; ++j) {
            long long b = primes[j];
            long long ab = a2 * b;
            if (ab > N) break;
            long long maxc2 = N / ab;
            long long mc = (long long)sqrtl((long double)maxc2);
            while ((mc + 1) * (mc + 1) <= maxc2) ++mc;
            while (mc * mc > maxc2) --mc;
            int k1 = j + 1;
            int k2 = (int)(upper_bound(primes.begin(), primes.end(), (int)mc) - primes.begin());
            if (k2 <= k1) break;  // larger b (and j) only makes this worse
            ans += k2 - k1;
        }
    }
    cout << ans << '\n';
    return 0;
}
