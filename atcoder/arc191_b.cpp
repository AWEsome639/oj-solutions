#include <bits/stdc++.h>
using namespace std;
// ARC191 B: X XOR N == X mod N; valid X = 2^k + y, y superset of m = N-2^k
static long long solve(long long N, long long K) {
    long long pw = 1; int k = 0;
    while ((pw << 1) <= N) { pw <<= 1; k++; }
    long long m = N - pw;
    vector<int> freeBits;
    for (int b = 0; b < k; b++) if (!((m >> b) & 1LL)) freeBits.push_back(b);
    long long cnt = 1LL << (long long)freeBits.size();
    if (K > cnt) return -1;
    long long y = m, r = K - 1;
    for (size_t i = 0; i < freeBits.size(); i++)
        if ((r >> (long long)i) & 1LL) y |= (1LL << freeBits[i]);
    return pw + y;
}
int main() {
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N, K; scanf("%lld %lld", &N, &K);
        printf("%lld\n", solve(N, K));
    }
    return 0;
}
