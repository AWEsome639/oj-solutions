#include <cstdio>
using namespace std;

const long long MOD = 1000000007LL;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long N;
        scanf("%lld", &N);
        long long ans = 0;
        for (long long p = 1; p <= N; p <<= 1) {
            long long M = N - p;
            if (M < 0) break;
            long long block = p << 1;
            long long q = (M + 1) / block;
            long long r = (M + 1) % block;
            long long tail = r < p ? r : p;
            long long cnt = q * p + tail;
            ans = (ans + cnt) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
