#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
int N;
long long X;
long long A[105], P[105], B[105], Q[105];
long long cd(long long v, long long d) { if (v <= 0) return 0; return (v + d - 1) / d; }
bool ok(long long W) {
    i128 tot = 0;
    for (int i = 0; i < N; i++) {
        long long bestc = -1;
        for (long long k = 0; k <= 200; k++) {
            long long rem = W - k * A[i];
            long long c = k * P[i] + (long long)cd(rem, B[i]) * Q[i];
            if (bestc < 0 || c < bestc) bestc = c;
        }
        for (long long t = 0; t <= 200; t++) {
            long long rem = W - t * B[i];
            long long c = t * Q[i] + (long long)cd(rem, A[i]) * P[i];
            if (bestc < 0 || c < bestc) bestc = c;
        }
        tot += bestc;
        if (tot > X) return false;
    }
    return tot <= X;
}
int main() {
    if (scanf("%d %lld", &N, &X) != 2) return 0;
    for (int i = 0; i < N; i++) scanf("%lld %lld %lld %lld", &A[i], &P[i], &B[i], &Q[i]);
    long long lo = 0, hi = 1000000000000000000LL / 100 * 100;
    hi = 2000000000LL;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (ok(mid)) lo = mid; else hi = mid - 1;
    }
    printf("%lld\n", lo);
    return 0;
}
