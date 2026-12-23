#include <bits/stdc++.h>
using namespace std;
int main() {
    const int MOD = 100007;
    const int MAXC = 1000;
    vector<int> cat(MAXC + 1, 0);
    cat[0] = 1;
    for (int n = 0; n < MAXC; ++n) {
        long long val = 0;
        for (int i = 0; i <= n; ++i) {
            val += 1LL * cat[i] * cat[n - i] % MOD;
            if (val >= (1LL << 62)) val %= MOD;
        }
        cat[n + 1] = (int)(val % MOD);
    }
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n;
        scanf("%d", &n);
        int idx = n - 2;
        if (idx < 0) idx = 0;
        if (idx > MAXC) idx = MAXC;
        out += to_string(cat[idx] % MOD);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
