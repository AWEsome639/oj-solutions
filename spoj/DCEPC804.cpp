#include <bits/stdc++.h>
using namespace std;

const int MAXP = 1000005;
int primes[MAXP], pcnt = 0;
bool comp[MAXP];

void sieve() {
    for (int i = 2; i < MAXP; i++) {
        if (!comp[i]) primes[pcnt++] = i;
        for (int j = 0; j < pcnt && (long long)i * primes[j] < MAXP; j++) {
            comp[i * primes[j]] = true;
            if (i % primes[j] == 0) break;
        }
    }
}

bool dfs(int k, int start) {
    if (k == 1) return true;
    for (int i = start; i < pcnt; i++) {
        int p = primes[i];
        if (p - 1 > k) break;
        if (k % (p - 1) != 0) continue;
        // exponent e = 1
        if (dfs(k / (p - 1), i + 1)) return true;
        // exponent e >= 2: factor p^(e-1)*(p-1)
        long long f = p - 1;
        while (true) {
            f *= p;
            if (f > k) break;
            if (k % f == 0 && dfs(k / (int)f, i + 1)) return true;
        }
    }
    return false;
}

int main() {
    sieve();
    int T;
    scanf("%d", &T);
    while (T--) {
        long long a, b, c, k;
        scanf("%lld %lld %lld %lld", &a, &b, &c, &k);
        // b^2 >= 4ac makes f_min = c - b^2/(4a) <= 0, so every positive integer
        // y lies in the range of f(x); answer is yes iff phi(y)=k has a solution.
        bool yes = dfs((int)k, 0);
        printf(yes ? "Yes\n" : "No\n");
    }
    return 0;
}
