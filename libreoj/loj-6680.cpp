#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { puts("0"); return 0; }

    // lp: least prime; exp: exponent of lp; hp/sp: h(p^e)/s(p^e) for lp-part;
    // rem: remaining coprime part; h = g*id, s = g*1 (both multiplicative).
    vector<int> lp(n + 1, 0), hp(n + 1, 0), sp(n + 1, 0);
    vector<int> rem(n + 1, 0), h(n + 1, 0), s(n + 1, 0);
    vector<unsigned char> expv(n + 1, 0);
    vector<int> primes;
    primes.reserve(n > 100 ? n / 10 : 10);

    h[1] = 1;
    s[1] = 1;
    long long cur = 1; // f(1) = 1
    int ans = 1;

    for (int i = 2; i <= n; ++i) {
        if (lp[i] == 0) {
            lp[i] = i;
            expv[i] = 1;
            int g1 = i ^ 1;
            hp[i] = (i + g1) % MOD;
            sp[i] = (1 + g1) % MOD;
            rem[i] = 1;
            h[i] = hp[i];
            s[i] = sp[i];
            primes.push_back(i);
        }

        {
            int d = (int)((2LL * h[i] - s[i]) % MOD);
            if (d < 0) d += MOD;
            cur += d;
            if (cur >= MOD) cur -= MOD;
            ans ^= (int)cur;
        }

        int lpi = lp[i];
        for (size_t k = 0; k < primes.size(); ++k) {
            int p = primes[k];
            if (p > lpi) break;
            long long vv = (long long)i * p;
            if (vv > n) break;
            int v = (int)vv;
            lp[v] = p;
            if (p == lpi) {
                int e = (int)expv[i] + 1;
                expv[v] = (unsigned char)e;
                int g = p ^ e;
                hp[v] = (int)(((long long)p * hp[i] + g) % MOD);
                int sv = sp[i] + g;
                if (sv >= MOD) sv -= MOD;
                sp[v] = sv;
                int r = rem[i];
                rem[v] = r;
                h[v] = (int)((long long)h[r] * hp[v] % MOD);
                s[v] = (int)((long long)s[r] * sp[v] % MOD);
            } else {
                expv[v] = 1;
                int g = p ^ 1;
                int hpv = p + g;
                if (hpv >= MOD) hpv -= MOD;
                int spv = 1 + g;
                if (spv >= MOD) spv -= MOD;
                hp[v] = hpv;
                sp[v] = spv;
                rem[v] = i;
                h[v] = (int)((long long)h[i] * hpv % MOD);
                s[v] = (int)((long long)s[i] * spv % MOD);
            }
        }
    }

    printf("%d\n", ans);
    return 0;
}
