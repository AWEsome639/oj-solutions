#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    vector<long long> a; // base 1e9, little endian
    BigInt() { a.push_back(0); }
    BigInt(long long x) {
        if (x == 0) a.push_back(0);
        while (x > 0) {
            a.push_back(x % 1000000000LL);
            x /= 1000000000LL;
        }
    }
    void multiplySmall(long long m) {
        if (m == 0) { a.clear(); a.push_back(0); return; }
        long long carry = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            long long cur = a[i] * m + carry;
            a[i] = cur % 1000000000LL;
            carry = cur / 1000000000LL;
        }
        while (carry > 0) {
            a.push_back(carry % 1000000000LL);
            carry /= 1000000000LL;
        }
    }
    string toString() const {
        if (a.empty()) return "0";
        string s = to_string(a.back());
        for (int i = (int)a.size() - 2; i >= 0; --i) {
            string t = to_string(a[i]);
            while ((int)t.size() < 9) t = "0" + t;
            s += t;
        }
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // sieve primes up to 10000
    const int MAXN = 10000;
    vector<bool> isPrime(MAXN + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= MAXN; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAXN; j += i) isPrime[j] = false;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= MAXN; ++i) if (isPrime[i]) primes.push_back(i);

    int N;
    while (cin >> N && N != 0) {
        BigInt ans(1);
        for (int p : primes) {
            if (p > N) break;
            int e = 0;
            long long q = p;
            while (q <= N) {
                e += N / (int)q;
                q *= p;
            }
            long long factor = 2LL * e + 1;
            ans.multiplySmall(factor);
        }
        cout << ans.toString() << "\n";
    }
    return 0;
}
