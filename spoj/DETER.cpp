#include <bits/stdc++.h>
// Fast IO, precompute phi and prefix products

using namespace std;
typedef long long ll;

const int MAXN = 2000000;
const int MOD = 1000003;

int phi[MAXN + 1];
int pref[MAXN + 1];

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Sieve for Euler's totient function
    for (int i = 0; i <= MAXN; ++i) phi[i] = i;
    for (int i = 2; i <= MAXN; ++i) {
        if (phi[i] == i) { // i is prime
            for (int j = i; j <= MAXN; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }

    // Prefix product of phi modulo MOD
    pref[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        pref[i] = (ll)pref[i - 1] * phi[i] % MOD;
    }

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        cout << pref[N] << '\n';
    }
    return 0;
}
