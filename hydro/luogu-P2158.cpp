#include <bits/stdc++.h>
using namespace std;

const int MAXN = 40005;

int primes[MAXN];
int pcnt = 0;
int phi[MAXN];
bool comp[MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n == 1) {
        // Only C himself is present, nobody else is visible
        printf("0\n");
        return 0;
    }

    // Linear sieve computing Euler phi for every value up to n
    phi[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!comp[i]) {
            primes[pcnt++] = i;
            phi[i] = i - 1;
        }
        for (int j = 0; j < pcnt; j++) {
            int p = primes[j];
            long long v = 1LL * i * p;
            if (v > n) break;
            comp[v] = true;
            if (i % p == 0) {
                phi[v] = phi[i] * p;
                break;
            } else {
                phi[v] = phi[i] * (p - 1);
            }
        }
    }

    long long sum = 0;
    for (int i = 1; i <= n - 1; i++) sum += phi[i];

    // One student on the main diagonal plus two symmetric triangles
    printf("%lld\n", 2 * sum + 1);
    return 0;
}
