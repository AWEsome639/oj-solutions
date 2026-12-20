#include <bits/stdc++.h>
using namespace std;

const int MAXN = 50000;

int mu[MAXN + 1];
int prefMu[MAXN + 1];
int primes[6000];
bool isComposite[MAXN + 1];
int divisorCount[MAXN + 1];
long long prefDivisorSum[MAXN + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Linear sieve for Mobius function.
    mu[1] = 1;
    int primeCount = 0;
    for (int i = 2; i <= MAXN; ++i) {
        if (!isComposite[i]) {
            primes[primeCount++] = i;
            mu[i] = -1;
        }
        for (int j = 0; j < primeCount && i * primes[j] <= MAXN; ++j) {
            int v = i * primes[j];
            isComposite[v] = true;
            if (i % primes[j] == 0) {
                mu[v] = 0;
                break;
            } else {
                mu[v] = -mu[i];
            }
        }
    }

    for (int i = 1; i <= MAXN; ++i) {
        prefMu[i] = prefMu[i - 1] + mu[i];
    }

    // divisorCount[k] = d(k), computed by a harmonic sieve.
    for (int i = 1; i <= MAXN; ++i) {
        for (int j = i; j <= MAXN; j += i) {
            ++divisorCount[j];
        }
    }

    // prefDivisorSum[k] = sum_{i=1..k} d(i).
    for (int i = 1; i <= MAXN; ++i) {
        prefDivisorSum[i] = prefDivisorSum[i - 1] + divisorCount[i];
    }

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;

        long long answer = 0;
        int limit = min(n, m);

        // d(i*j) = sum_{x|i} sum_{y|j} [gcd(x,y)=1].
        // Use Mobius inversion and group equal values of n/l and m/l.
        for (int l = 1; l <= limit; ) {
            int qn = n / l;
            int qm = m / l;
            int r = min(n / qn, m / qm);

            answer += 1LL * (prefMu[r] - prefMu[l - 1])
                    * prefDivisorSum[qn]
                    * prefDivisorSum[qm];

            l = r + 1;
        }

        cout << answer << '\n';
    }

    return 0;
}
