#include <bits/stdc++.h>
using namespace std;

// Sieve of Eratosthenes up to MAXN
const int MAXN = 100000000;
vector<int> primes;

// Fast sieve using vector<bool>
void sieve() {
    vector<bool> is_prime(MAXN + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * 1LL * i <= MAXN; ++i) {
        if (is_prime[i]) {
            for (int j = i * 1LL * i; j <= MAXN; j += i) {
                is_prime[j] = false;
            }
        }
    }
    for (int i = 2; i <= MAXN; ++i) {
        if (is_prime[i]) primes.push_back(i);
    }
}

// Find minimal r such that r*(r+1)/2 >= k
int find_row(int k) {
    // Solve r^2 + r - 2k >= 0
    // r = ceil((-1 + sqrt(1 + 8k))/2)
    long long left = 1, right = 10000; // 10000 is safe for k up to 5.8e6
    while (left < right) {
        long long mid = (left + right) / 2;
        if (mid * (mid + 1) / 2 >= k)
            right = mid;
        else
            left = mid + 1;
    }
    return (int)left;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        auto it = lower_bound(primes.begin(), primes.end(), n);
        if (it == primes.end() || *it != n) {
            cout << -1 << '\n';
        } else {
            int idx = it - primes.begin(); // 0-based
            int k = idx + 1; // 1-based prime index
            int r = find_row(k);
            int prev = (r - 1) * r / 2;
            int col = k - prev;
            cout << r << ' ' << col << '\n';
        }
    }
    return 0;
}
