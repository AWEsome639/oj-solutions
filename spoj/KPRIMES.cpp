#include <bits/stdc++.h>
using namespace std;

// Sieve of Eratosthenes up to 10000
const int MAXN = 10000 + 1;
bool isPrime[MAXN];

void sieve() {
    fill(isPrime, isPrime + MAXN, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i < MAXN; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j < MAXN; j += i) {
                isPrime[j] = false;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();

    int T;
    cin >> T;
    for (int caseNum = 1; caseNum <= T; ++caseNum) {
        int N, K;
        cin >> N >> K;
        vector<int> primes(K);
        for (int i = 0; i < K; ++i) {
            cin >> primes[i];
        }
        int cnt = 0;
        for (int x = 4; x <= N; ++x) {
            if (isPrime[x]) continue; // skip primes
            bool divisible = false;
            for (int i = 0; i < K; ++i) {
                if (x % primes[i] == 0) {
                    divisible = true;
                    break;
                }
            }
            if (!divisible) ++cnt;
        }
        cout << "Case " << caseNum << ": " << cnt << '\n';
    }
    return 0;
}
