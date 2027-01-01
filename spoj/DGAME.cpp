#include <bits/stdc++.h>
using namespace std;

static const long long P = 1000000007LL;

static long long pw(long long a, long long n) {
    long long r = 1;
    a %= P;
    while (n > 0) {
        if (n & 1) r = r * a % P;
        a = a * a % P;
        n >>= 1;
    }
    return r;
}

static long long xor1toN(long long N) {
    int r = (int)(N & 3);
    if (r == 0) return N;
    if (r == 1) return 1;
    if (r == 2) return N + 1;
    return 0;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        long long N;
        scanf("%lld", &N);
        long long X = xor1toN(N);
        long long part1 = pw(2, N);

        long long W;
        if (X == 0) {
            W = 0;
        } else {
            int m = 0;
            long long t = X;
            while (t >>= 1) ++m;
            long long b = 1LL << (m + 1);
            long long h = 1LL << m;
            long long rem = (N + 1) % b;
            W = ((N + 1) / b) * h + (rem > h ? rem - h : 0);
        }
        printf("%lld %lld\n", part1, W);
    }
    return 0;
}
