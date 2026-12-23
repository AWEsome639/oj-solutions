#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> qs(T);
    int maxN = 0;
    for (int i = 0; i < T; ++i) {
        scanf("%d", &qs[i]);
        if (qs[i] > maxN) maxN = qs[i];
    }
    vector<long long> p(maxN + 1, 0);
    p[0] = 1;
    for (int n = 1; n <= maxN; ++n) {
        long long val = 0;
        for (long long k = 1;; ++k) {
            long long g1 = k * (3 * k - 1) / 2;
            if (g1 > n) break;
            long long sign = (k & 1) ? 1 : -1;
            long long term = p[n - g1];
            long long g2 = k * (3 * k + 1) / 2;
            if (g2 <= n) term += p[n - g2];
            val += sign * (term % MOD);
            if (val > (long long)MOD * MOD || val < -(long long)MOD * MOD) val %= MOD;
        }
        val %= MOD;
        if (val < 0) val += MOD;
        p[n] = val;
    }
    const long long INV2 = (MOD + 1) / 2;
    string out;
    for (int qi = 0; qi < T; ++qi) {
        int n = qs[qi];
        long long A = 0;
        if ((n & 1) == 0) A += p[n / 2];
        for (long long k = 1;; ++k) {
            long long g1 = k * (3 * k - 1) / 2;
            if (g1 > n) break;
            long long sg = (k & 1) ? -1 : 1;
            if (((n - g1) & 1) == 0) A += sg * p[(n - g1) / 2];
            long long g2 = k * (3 * k + 1) / 2;
            if (g2 <= n && ((n - g2) & 1) == 0) A += sg * p[(n - g2) / 2];
        }
        A %= MOD;
        if (A < 0) A += MOD;
        long long ans;
        if ((n & 1) == 0) ans = (p[n] - A + MOD) % MOD * INV2 % MOD;
        else ans = (p[n] + A) % MOD * INV2 % MOD;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
