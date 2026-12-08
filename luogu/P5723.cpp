// Luogu P5723 - Prime pocket.
// Take primes 2,3,5,... in order while the running sum stays at most L.
// Print each accepted prime on its own line, then the count. L <= 100000.
#include <cstdio>

int main() {
    int L = 0;
    if (scanf("%d", &L) != 1) return 0;
    const int MAXV = 100005;
    static bool comp[MAXV];
    for (int i = 2; (long long)i * i < MAXV; ++i) {
        if (!comp[i]) {
            for (int j = i * i; j < MAXV; j += i) comp[j] = true;
        }
    }
    long long sum = 0;
    int cnt = 0;
    for (int p = 2; p < MAXV; ++p) {
        if (comp[p]) continue;
        if (sum + p > L) break;
        sum += p;
        ++cnt;
        printf("%d\n", p);
    }
    printf("%d\n", cnt);
    return 0;
}
