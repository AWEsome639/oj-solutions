#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    long long cnt[32] = {0};
    for (int i = 0; i < N; ++i) {
        long long a;
        scanf("%lld", &a);
        for (int b = 0; b <= 30; ++b) {
            if ((a >> b) & 1LL) ++cnt[b];
        }
    }
    long long ans = 0, pw = 1;
    for (int b = 0; b <= 30; ++b) {
        long long pairs = cnt[b] * (cnt[b] - 1) / 2 % MOD;
        ans = (ans + pairs * pw) % MOD;
        pw = pw * 2 % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
