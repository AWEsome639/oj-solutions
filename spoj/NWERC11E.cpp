#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    char s[100005];
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) break;
        if (scanf("%s", s) != 1) break;
        int len = (int)strlen(s);
        if (len != n) n = len;   // safety: trust the actual queue length

        // count[c] = number of people in the group, last[c] = last (max) position
        long long count[256];
        long long last[256];
        for (int c = 0; c < 256; c++) { count[c] = 0; last[c] = 0; }

        for (int i = 0; i < n; i++) {
            unsigned char c = (unsigned char)s[i];
            count[c] += 1;
            last[c] = (long long)i + 1;   // i grows, so the final value is the max position
        }

        long long sumLast = 0;  // sum of (group size * last position)
        long long sumSq = 0;    // sum of (group size)^2
        for (int c = 0; c < 256; c++) {
            if (count[c] > 0) {
                sumLast += count[c] * last[c];
                sumSq += count[c] * count[c];
            }
        }

        long long N = (long long)n;
        // Best case: each group stands as one contiguous block, so the total
        // becomes (N^2 + sum size^2) / 2 (independent of the order of blocks).
        long long best = (N * N + sumSq) / 2;
        long long saved = 5LL * (sumLast - best);
        printf("%lld\n", saved);
    }
    return 0;
}
