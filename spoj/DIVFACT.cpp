#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    const int MAXN = 50000;
    vector<bool> isPrime(MAXN + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= MAXN; ++i) {
        if (isPrime[i]) for (int j = i * i; j <= MAXN; j += i) isPrime[j] = false;
    }
    vector<int> primes;
    for (int i = 2; i <= MAXN; ++i) if (isPrime[i]) primes.push_back(i);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        if (N <= 1) { out += "1\n"; continue; }
        long long ans = 1;
        for (int p : primes) {
            if (p > N) break;
            int tmp = N, e = 0;
            while (tmp > 0) { tmp /= p; e += tmp; }
            ans = ans * (long long)(e + 1) % MOD;
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
