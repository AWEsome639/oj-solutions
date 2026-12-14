#include <bits/stdc++.h>
using namespace std;

static char S[5000005];

int main() {
    if (scanf("%s", S) != 1) return 0;
    int k;
    if (scanf("%d", &k) != 1) return 0;
    size_t n = strlen(S);
    if ((size_t)k > n) { printf("0\n"); return 0; }

    int code[256];
    memset(code, 0, sizeof(code));
    code[(int)'A'] = 0; code[(int)'C'] = 1; code[(int)'G'] = 2; code[(int)'T'] = 3;

    size_t m = n - (size_t)k + 1;
    vector<unsigned long long> h(m);

    if (k <= 31) {
        /* exact: base-4 value fits into 62 bits */
        unsigned long long v = 0;
        for (int i = 0; i < k; ++i) v = (v << 2) | (unsigned)code[(int)S[i]];
        h[0] = v;
        unsigned long long mask = (k == 32) ? ~0ULL : ((1ULL << (2 * k)) - 1ULL);
        for (size_t i = 1; i < m; ++i) {
            v = ((v << 2) | (unsigned)code[(int)S[i + k - 1]]) & mask;
            h[i] = v;
        }
    } else {
        /* long k: 64-bit rolling hash, base 1000003 */
        const unsigned long long B = 1000003ULL;
        unsigned long long pw = 1, v = 0;
        for (int i = 0; i < k; ++i) { v = v * B + (unsigned)code[(int)S[i]] + 1; pw *= B; }
        h[0] = v;
        for (size_t i = 1; i < m; ++i) {
            v = v * B + (unsigned)code[(int)S[i + k - 1]] + 1 - pw * ((unsigned)code[(int)S[i - 1]] + 1);
            h[i] = v;
        }
    }

    sort(h.begin(), h.end());
    size_t best = 1, cur = 1;
    for (size_t i = 1; i < m; ++i) {
        if (h[i] == h[i - 1]) { ++cur; if (cur > best) best = cur; }
        else cur = 1;
    }
    printf("%llu\n", (unsigned long long)best);
    return 0;
}
