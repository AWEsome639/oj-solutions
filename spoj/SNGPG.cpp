#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef unsigned __int128 u128;
static ull modpow(ull a, ull e, ull m) {
    ull r = 1 % m;
    a %= m;
    while (e) {
        if (e & 1) r = (ull)((u128)r * a % m);
        a = (ull)((u128)a * a % m);
        e >>= 1;
    }
    return r;
}
static bool isPrime64(ull n) {
    if (n < 2) return false;
    for (ull p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }
    ull d = n - 1, s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (ull a : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL}) {
        if (a >= n) continue;
        ull x = modpow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (ull r = 1; r < s; ++r) {
            x = (ull)((u128)x * x % n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}
int main() {
    const int MAXP = 100000;
    vector<bool> isp(MAXP + 1, true);
    isp[0] = true; isp[1] = true; // considered prime for this problem
    for (int i = 2; i * i <= MAXP; ++i)
        if (isp[i]) for (int j = i * i; j <= MAXP; j += i) isp[j] = false;
    vector<int> pref(MAXP + 1, 0);
    for (int p = 0; p <= MAXP; ++p) {
        bool good = false;
        if (isp[p]) {
            ull x = (ull)p * (ull)p;
            good = isPrime64(x + 1) || isPrime64(x + 2);
        }
        pref[p] = (p ? pref[p - 1] : 0) + (good ? 1 : 0);
    }
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int a, b;
        scanf("%d %d", &a, &b);
        int ans = pref[b] - (a > 0 ? pref[a - 1] : 0);
        printf("%d\n", ans);
    }
    return 0;
}
