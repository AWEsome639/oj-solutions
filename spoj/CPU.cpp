#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

bool isPrime32(int n) {
    if (n < 2) return false;
    for (int p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0) return n == p;
    }
    int d = n - 1, s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (int a : {2, 7, 61}) {
        if (a % n == 0) continue;
        i128 x = 1, base = a % n, dd = d;
        while (dd) {
            if (dd & 1) x = (x * base) % n;
            base = (base * base) % n;
            dd >>= 1;
        }
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = (x * x) % n;
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int LIM = 50000;
    vector<bool> isComp(LIM + 1, false);
    vector<int> primes;
    for (int i = 2; i <= LIM; ++i) {
        if (!isComp[i]) {
            primes.push_back(i);
            if ((int64)i * i <= LIM)
                for (int64 j = (int64)i * i; j <= LIM; j += i)
                    isComp[(int)j] = true;
        }
    }

    vector<int> explosive;
    const int64 MAXV = 2000000000LL;

    for (int p1 : primes) {
        if (p1 > 1259) break;
        for (int p2 : primes) {
            if (p2 <= p1) continue;
            if ((int64)p1 * p2 * p2 > MAXV) break;
            if ((p2 - p1) % (p1 - 1) != 0) continue;
            int A = (p2 - p1) / (p1 - 1);
            int B = p1 - A;
            if (A <= 0) continue;
            int64 prod = (int64)p1 * p2;
            int cur = p2;
            int len = 2;
            while (true) {
                int64 nxt64 = (int64)A * cur + B;
                if (nxt64 > MAXV) break;
                int nxt = (int)nxt64;
                if (!isPrime32(nxt)) break;
                if (prod * nxt > MAXV) break;
                prod *= nxt;
                cur = nxt;
                ++len;
                if (len >= 3) explosive.push_back((int)prod);
            }
        }
    }

    sort(explosive.begin(), explosive.end());
    explosive.erase(unique(explosive.begin(), explosive.end()), explosive.end());

    int T;
    cin >> T;
    while (T--) {
        int xL, xH;
        cin >> xL >> xH;
        auto itL = lower_bound(explosive.begin(), explosive.end(), xL);
        auto itH = upper_bound(explosive.begin(), explosive.end(), xH);
        cout << (itH - itL) << '\n';
    }

    return 0;
}
