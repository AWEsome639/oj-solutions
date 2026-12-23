#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
static int nextInt() {
    int c = getchar_unlocked();
    while (c < '0' || c > '9') { if (c == EOF) return 0; c = getchar_unlocked(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
    return x;
}
int main() {
    int T = nextInt();
    string out;
    out.reserve(1 << 20);
    while (T--) {
        int n = nextInt(), q = nextInt();
        vector<long long> p0(n + 1, 0), p1(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            long long a = nextInt() % MOD;
            p0[i] = p0[i - 1] + a; if (p0[i] >= MOD) p0[i] -= MOD;
            p1[i] = (p1[i - 1] + a * i) % MOD;
        }
        while (q--) {
            int w = nextInt(), x = nextInt(), y = nextInt(), z = nextInt();
            int l = x + y, r = x + z;
            long long sa = p0[r] - p0[l - 1]; if (sa < 0) sa += MOD;
            long long sja = p1[r] - p1[l - 1]; if (sja < 0) sja += MOD;
            long long coef = (long long)w - x;
            coef %= MOD; if (coef < 0) coef += MOD;
            long long ans = (sja + coef * sa) % MOD;
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
