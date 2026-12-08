// P1161 Turning on lights
// Operation i toggles the lamps with index floor(k * a_i) for k = 1..t_i.
// Toggle every such lamp in a marker array; at the end exactly one lamp is on.
// The coefficient a_i is read as a string with exactly six decimals so that
// floor(k * a) is computed with pure integer arithmetic, never with floating point.
// Pure ASCII source. C++14. The largest lamp index is at most 2000000.
#include <cstdio>
#include <cstring>

char lamp[2000005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        char buf[64];
        int t;
        if (scanf("%63s %d", buf, &t) != 2) return 0;
        long long ip = 0, fp = 0;
        int seen = 0, fdig = 0;
        for (int j = 0; buf[j]; ++j) {
            if (buf[j] == '.') { seen = 1; continue; }
            if (buf[j] < '0' || buf[j] > '9') continue;
            if (!seen) ip = ip * 10 + (buf[j] - '0');
            else if (fdig < 6) { fp = fp * 10 + (buf[j] - '0'); ++fdig; }
        }
        while (fdig < 6) { fp *= 10; ++fdig; }
        long long a = ip * 1000000LL + fp;
        for (int k = 1; k <= t; ++k) {
            long long idx = (a * (long long)k) / 1000000LL;
            if (idx >= 0 && idx <= 2000000) lamp[idx] ^= 1;
        }
    }
    for (int i = 1; i <= 2000000; ++i) {
        if (lamp[i]) {
            printf("%d\n", i);
            return 0;
        }
    }
    return 0;
}
