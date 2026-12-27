#include <bits/stdc++.h>
using namespace std;

// Compute total energy loss:
// loss(x, y) = 2 * gcd(x, y) - 1
// total = 2 * sum_{x=1..n} sum_{y=1..m} gcd(x, y) - n * m
// and sum_{x,y} gcd(x, y) = sum_{d=1..min(n,m)} phi(d) * floor(n/d) * floor(m/d)

int main() {
    long long n = 0, m = 0;
    if (!(cin >> n >> m)) return 0;

    long long lim = (n < m) ? n : m;   // d only goes up to min(n, m)
    int N = (int)lim;

    // Sieve for Euler's totient function
    vector<int> phi(N + 1);
    for (int i = 0; i <= N; ++i) phi[i] = i;
    for (int i = 2; i <= N; ++i) {
        if (phi[i] == i) {            // i is prime
            for (int j = i; j <= N; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }

    long long total = 0;
    for (int d = 1; d <= N; ++d) {
        long long cntX = n / d;
        long long cntY = m / d;
        total += (long long)phi[d] * cntX * cntY;
    }

    long long answer = 2LL * total - n * m;
    cout << answer << endl;
    return 0;
}
