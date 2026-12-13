#include <bits/stdc++.h>
using namespace std;

static inline int readInt(const char *&p) {
    while (*p && (*p < '0' || *p > '9') && *p != '-') ++p;
    int sign = 1;
    if (*p == '-') { sign = -1; ++p; }
    int v = 0;
    while (*p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); ++p; }
    return v * sign;
}

int main() {
    const size_t BUFSZ = 1u << 22;
    static char *buf = (char *)malloc(BUFSZ);
    size_t len = fread(buf, 1, BUFSZ, stdin);
    if (len == 0) return 0;
    const char *p = buf;
    const char *pend = buf + len;

    int n = readInt(p);
    if (n <= 0) { printf("0\n"); return 0; }

    vector<int> L(n), R(n), ord(n);
    int maxR = 0;
    for (int i = 0; i < n; i++) {
        if (p >= pend) { n = i; break; }
        L[i] = readInt(p);
        R[i] = readInt(p);
        ord[i] = i;
        if (R[i] > maxR) maxR = R[i];
    }

    sort(ord.begin(), ord.begin() + n, [&](int a, int b) { return R[a] < R[b]; });

    vector<int> dp((size_t)maxR + 2, 0);
    int ptr = 0;
    for (int i = 0; i <= maxR; i++) {
        int best = (i > 0) ? dp[i - 1] : 0;
        while (ptr < n && R[ord[ptr]] == i) {
            int l = L[ord[ptr]];
            int base = (l >= 1) ? dp[l - 1] : 0;
            int cand = base + (i - l + 1);
            if (cand > best) best = cand;
            ++ptr;
        }
        dp[i] = best;
    }
    printf("%d\n", dp[maxR]);
    return 0;
}
