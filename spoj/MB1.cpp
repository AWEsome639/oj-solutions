#include <bits/stdc++.h>
using namespace std;

bool isPrime(int x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (int d = 3; 1LL * d * d <= x; d += 2) {
        if (x % d == 0) return false;
    }
    return true;
}

int reverseDigits(int x) {
    int r = 0;
    while (x > 0) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> pp;
    int pw10[10];
    pw10[0] = 1;
    for (int i = 1; i < 10; ++i) pw10[i] = pw10[i - 1] * 10;

    for (int len = 1; (int)pp.size() < 113; ++len) {
        if (len == 1) {
            for (int d = 1; d <= 9; ++d) {
                if (isPrime(d)) pp.push_back(d);
                if ((int)pp.size() == 113) break;
            }
        } else if (len % 2 == 0) {
            if (len > 2) continue; // Every even-length palindrome > 11 is divisible by 11.
            int half = len / 2;
            int from = pw10[half - 1];
            int to = pw10[half];
            for (int first = from; first < to; ++first) {
                int p = first * pw10[half] + reverseDigits(first);
                if (isPrime(p)) pp.push_back(p);
                if ((int)pp.size() == 113) break;
            }
        } else {
            int half = (len + 1) / 2;
            int from = pw10[half - 1];
            int to = pw10[half];
            for (int first = from; first < to; ++first) {
                int p = first * pw10[half - 1] + reverseDigits(first / 10);
                if (isPrime(p)) pp.push_back(p);
                if ((int)pp.size() == 113) break;
            }
        }
    }

    int maxM = 1;
    vector<int> mvals(pp.size());
    for (size_t i = 0; i < pp.size(); ++i) {
        int x = pp[i], m = 1;
        while (x > 0) {
            int d = x % 10;
            if (d != 0) m *= d;
            x /= 10;
        }
        mvals[i] = m;
        if (m > maxM) maxM = m;
    }

    vector<int> primes;
    int limit = max(10, maxM * 2);
    while (true) {
        vector<bool> composite(limit + 1, false);
        primes.clear();
        for (int i = 2; i <= limit; ++i) {
            if (!composite[i]) {
                primes.push_back(i);
                if (1LL * i * i <= limit) {
                    for (long long j = 1LL * i * i; j <= limit; j += i)
                        composite[(int)j] = true;
                }
            }
        }
        if ((int)primes.size() >= maxM) break;
        limit *= 2;
    }

    int Z;
    cin >> Z;
    while (Z--) {
        int n;
        cin >> n;
        cout << pp[n - 1] << ' ' << primes[mvals[n - 1] - 1] << '\n';
    }
    return 0;
}
