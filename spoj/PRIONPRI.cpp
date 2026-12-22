#include <bits/stdc++.h>
using namespace std;

const int SQ = 31623; // sqrt(1e9) ~= 31622.77
vector<int> primes;

void sieve() {
    vector<bool> is_prime(SQ + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= SQ; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i * 2; j <= SQ; j += i) is_prime[j] = false;
        }
    }
}

bool isPrime(int n) {
    if (n < 2) return false;
    for (int p : primes) {
        if (p * p > n) break;
        if (n % p == 0) return false;
    }
    return true;
}

int main() {
    sieve();
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        if (isPrime(n)) puts("YES");
        else puts("NO");
    }
    return 0;
}