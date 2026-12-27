#include <bits/stdc++.h>
using namespace std;

vector<int> spf;

void sieve(int n) {
    spf.assign(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            if ((long long)i * i <= n) {
                for (int j = i * i; j <= n; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
        }
    }
}

vector<int> distinct_primes(int x) {
    vector<int> res;
    while (x > 1) {
        int p = spf[x];
        res.push_back(p);
        while (x % p == 0) x /= p;
    }
    return res;
}

long long count_coprime(const vector<int>& primes, long long L) {
    int m = (int)primes.size();
    long long total = 0;
    for (int mask = 0; mask < (1 << m); ++mask) {
        long long prod = 1;
        int bits = 0;
        bool overflow = false;
        for (int i = 0; i < m; ++i) {
            if (mask & (1 << i)) {
                if (prod > L / primes[i]) {
                    overflow = true;
                    break;
                }
                prod *= primes[i];
                bits++;
            }
        }
        if (overflow) continue;
        if (bits % 2 == 0) total += L / prod;
        else total -= L / prod;
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int A, B;
    long long L;
    cin >> A >> B;
    cin >> L;

    int H = A + B;
    sieve(H);

    vector<int> primesH = distinct_primes(H);
    long long cH = count_coprime(primesH, L);

    long long insecure = 0, secure = 0, super = 0;

    // boundary rows u=0 and u=H
    // each: super=1, secure=cH-1, insecure=L-cH
    super += 2;
    secure += 2 * (cH - 1);
    insecure += 2 * (L - cH);

    for (int u = 1; u <= H - 1; ++u) {
        vector<int> p1 = distinct_primes(u);
        vector<int> p2 = distinct_primes(H - u);

        long long c1 = count_coprime(p1, L);
        long long c2 = count_coprime(p2, L);

        // union of p1 and p2
        vector<int> punion = p1;
        for (int p : p2) {
            bool found = false;
            for (int q : punion) {
                if (q == p) { found = true; break; }
            }
            if (!found) punion.push_back(p);
        }
        long long cb = count_coprime(punion, L);

        super += cb;
        secure += c1 + c2 - 2 * cb;
        insecure += L - (c1 + c2 - cb);
    }

    cout << insecure << "\n" << secure << "\n" << super << "\n";
    return 0;
}
