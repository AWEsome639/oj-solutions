#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static const int PR[15] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};
    const int M = 1 << 15;
    const int FULL = M - 1;
    static long long f[1 << 15], F[1 << 15];
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        memset(f, 0, sizeof(f));
        for (int i = 0; i < N; ++i) {
            long long x;
            scanf("%lld", &x);
            int mask = 0;
            for (int b = 0; b < 15; ++b) if (x % PR[b] == 0) mask |= (1 << b);
            f[mask]++;
        }
        memcpy(F, f, sizeof(F));
        for (int b = 0; b < 15; ++b) {
            for (int mask = 0; mask < M; ++mask) {
                if (mask & (1 << b)) F[mask] += F[mask ^ (1 << b)];
            }
        }
        long long ans = 0;
        for (int mask = 0; mask < M; ++mask) {
            if (!f[mask]) continue;
            int comp = FULL ^ mask;
            long long cnt = F[comp];
            int mm = mask;
            while (mm) {
                int b = __builtin_ctz(mm);
                mm &= mm - 1;
                cnt += F[comp | (1 << b)] - F[comp];
            }
            ans += f[mask] * cnt;
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
