#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static const int MAXN = 1000000;
static int p2[MAXN + 1], p3[MAXN + 1], p4[MAXN + 1];
int main() {
    p2[0] = p3[0] = p4[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        p2[i] = (long long)p2[i - 1] * 2 % MOD;
        p3[i] = (long long)p3[i - 1] * 3 % MOD;
        p4[i] = (long long)p4[i - 1] * 4 % MOD;
    }
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n;
        scanf("%d", &n);
        long long ans = (p4[n] - 2LL * p3[n] % MOD + p2[n]) % MOD;
        if (ans < 0) ans += MOD;
        out += to_string((int)ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
