#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const int MAXN = 100000 + 5;
    vector<long long> pow2(MAXN);
    pow2[0] = 1;
    for (int i = 1; i < MAXN; ++i) pow2[i] = pow2[i-1] * 2 % MOD;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        scanf("%d", &N);
        long long ans;
        if (N == 1) ans = 1;
        else ans = (long long)(N + 1) % MOD * pow2[N - 2] % MOD;
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
