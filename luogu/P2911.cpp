// P2911 USACO08OCT Bovine Bones G
// Enumerate every possible roll of three dice with S1, S2, S3 sides and count
// how often each total appears. Report the most frequent total; if several
// totals tie, report the smallest one.
// Pure ASCII source. C++14. Sides are at most 20 / 20 / 40, so brute force is fine.
#include <cstdio>

int cnt[100];

int main() {
    int s1, s2, s3;
    if (scanf("%d %d %d", &s1, &s2, &s3) != 3) return 0;
    for (int a = 1; a <= s1; ++a)
        for (int b = 1; b <= s2; ++b)
            for (int c = 1; c <= s3; ++c)
                ++cnt[a + b + c];
    int best = 0, bestSum = 0;
    for (int s = 3; s <= s1 + s2 + s3; ++s) {
        if (cnt[s] > best) {
            best = cnt[s];
            bestSum = s;
        }
    }
    printf("%d\n", bestSum);
    return 0;
}
