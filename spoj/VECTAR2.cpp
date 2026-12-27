#include <bits/stdc++.h>
// VECTAR2 - Changus Final Battle (minimum days)
// For each N, find minimal d >= 1 such that floor((d+1)^2/4) >= N

using namespace std;

// Fast input
inline void fastscan(int &x) {
    x = 0;
    char c = getchar_unlocked();
    while (c < '0' || c > '9') c = getchar_unlocked();
    for (; c >= '0' && c <= '9'; c = getchar_unlocked())
        x = x * 10 + (c - '0');
}

// Fast output
char outbuf[20 * 500005];
int outptr = 0;
inline void fastprint(int x) {
    char buf[20];
    int p = 0;
    if (x == 0) buf[p++] = '0';
    else {
        while (x) {
            buf[p++] = x % 10 + '0';
            x /= 10;
        }
    }
    while (p--) outbuf[outptr++] = buf[p];
    outbuf[outptr++] = '\n';
}

int main() {
    int T;
    fastscan(T);
    while (T--) {
        int N;
        fastscan(N);
        // Binary search for minimal d such that floor((d+1)^2/4) >= N
        int l = 1, r = 2 * 46341; // sqrt(2e9) ~ 46341, safe upper bound
        int ans = r;
        while (l <= r) {
            int m = l + (r - l) / 2;
            // Compute floor((m+1)^2/4)
            int64_t x = m + 1;
            int64_t val = (x * x) / 4;
            if (val >= N) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        fastprint(ans);
    }
    fwrite(outbuf, 1, outptr, stdout);
    return 0;
}
