// LOJ #5495 Periods of Words  (POI2006 R1)  displayId 5495 / API id 10046
// For every prefix s[0..i-1] find its MAXIMAL period length and sum them.
// A period is a non-empty proper prefix P such that A is a prefix of P repeated.
// If b is the shortest non-empty border of A (|A| = i), then the answer for A is i - b.
// The shortest border is the root-most non-zero node on the KMP fail chain.
// Path compression gives O(k) amortised.  k <= 1e6, time limit 200 ms.
#include <cstdio>
#include <cstring>

static const int MAXN = 1000005;
static char s[MAXN];
static int failArr[MAXN];
static int root[MAXN];   // root[i] = shortest non-empty border of prefix i (0 if none)

int main() {
    int k;
    if (scanf("%d", &k) != 1) return 0;
    scanf("%s", s);

    // KMP failure function, 1-indexed prefixes.
    failArr[0] = 0;
    failArr[1] = 0;
    for (int i = 1; i < k; ++i) {
        int j = failArr[i];
        while (j > 0 && s[i] != s[j]) j = failArr[j];
        failArr[i + 1] = (s[i] == s[j]) ? j + 1 : 0;
    }

    root[0] = 0;
    long long answer = 0;
    for (int i = 1; i <= k; ++i) {
        int f = failArr[i];
        if (f == 0) { root[i] = 0; continue; }
        // walk up until we hit a node whose own root is itself (i.e. fail == 0's child)
        int r = f;
        while (failArr[r] > 0) r = root[r];
        root[i] = r;
        answer += (long long)i - (long long)r;
    }
    printf("%lld\n", answer);
    return 0;
}
