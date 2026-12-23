#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    const int MAXN = 10000;
    vector<int> spf(MAXN + 1, 0);
    for (int i = 2; i <= MAXN; ++i) {
        if (spf[i] == 0) {
            for (int j = i; j <= MAXN; j += i) if (spf[j] == 0) spf[j] = i;
        }
    }
    vector<long long> ans(MAXN + 1, 1);
    ans[0] = ans[1] = 1;
    for (int n = 2; n <= MAXN; ++n) {
        int p = spf[n];
        int x = n;
        while (x % p == 0) x /= p;
        if (x == 1) ans[n] = ans[n - 1] * p % MOD;
        else ans[n] = ans[n - 1];
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        out += to_string(ans[N]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
