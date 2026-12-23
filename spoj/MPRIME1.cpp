#include <bits/stdc++.h>
using namespace std;

int main() {
    const int LIM = 11000;

    // Sieve of Eratosthenes to collect all primes up to LIM.
    vector<char> comp(LIM + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= LIM; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= LIM; j += i) {
                comp[(int)j] = 1;
            }
        }
    }

    int m = (int)primes.size();

    // ans[n] = number of ways to write n as a sum of consecutive primes.
    vector<int> ans(LIM + 1, 0);
    for (int i = 0; i < m; i++) {
        int s = 0;
        for (int j = i; j < m; j++) {
            s += primes[j];
            if (s > LIM) break;   // sums only grow, so stop early
            ans[s]++;
        }
    }

    int n;
    while (scanf("%d", &n) == 1 && n != 0) {
        printf("%d\n", ans[n]);
    }
    return 0;
}
