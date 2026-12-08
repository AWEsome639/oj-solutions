// LOJ #2994 "JOISC 2015 Day1" Copy and Paste 2
//
// Model: start with string S (length n).  N operations.  Operation i copies
// the substring occupying positions [A_i, B_i) of the current string and
// inserts that block at position C_i; afterwards the string is cut at length
// M (tail removed).  Output the first K characters of the final string.
//
// Key observation: K <= M (given K <= |S| <= min(M, ...)).  Cutting only
// removes a suffix, so the first K characters of the final string are exactly
// the first K characters of the *uncut* string.  Hence truncation never
// matters for the answer.
//
// Work backwards.  Let pos[j] be the current location (in the string after
// operation i) of the character that will end up at final index j.  Initially
// pos[j] = j.  Operation i maps post-op position p back to the pre-op string:
//   new = old[0,C) + old[A,B) + old[C, n)            (length grows by d=B-A)
// so
//   p <  C          -> p            (head part)
//   C <= p < C+d    -> A + (p-C)    (the inserted copy)
//   p >= C+d        -> p - d        (tail shifted right)
// Applying this for i = N..1 sentinel-free yields each final character's
// original index in S.  Complexity O(N*K), memory O(N+K).
//
// No modular arithmetic is involved, so no inverses/primality assumptions.
#include <cstdio>
#include <cstddef>
#include <string>
#include <vector>

int main() {
    int K = 0;
    long long M = 0;
    if (std::scanf("%d %lld", &K, &M) != 2) return 0;

    static char s[200005];
    if (std::scanf("%200004s", s) != 1) return 0;

    int N = 0;
    if (std::scanf("%d", &N) != 1) return 0;

    std::vector<long long> A((std::size_t)N), B((std::size_t)N), C((std::size_t)N);
    for (int i = 0; i < N; ++i) {
        if (std::scanf("%lld %lld %lld", &A[(std::size_t)i], &B[(std::size_t)i],
                       &C[(std::size_t)i]) != 3) return 0;
    }

    // pos[j] = position, inside the string after the current suffix of
    // operations has been undone, of the character that ends at final index j.
    std::vector<long long> pos((std::size_t)K);
    for (int j = 0; j < K; ++j) pos[(std::size_t)j] = (long long)j;

    for (int i = N - 1; i >= 0; --i) {
        const long long a = A[(std::size_t)i];
        const long long d = B[(std::size_t)i] - a;   // block length, d >= 1
        const long long c = C[(std::size_t)i];
        const long long cEnd = c + d;                // no overflow: <= 2e9
        for (int j = 0; j < K; ++j) {
            long long p = pos[(std::size_t)j];
            if (p < c) {
                // stays in place
            } else if (p < cEnd) {
                pos[(std::size_t)j] = a + (p - c);
            } else {
                pos[(std::size_t)j] = p - d;
            }
        }
    }

    std::string out((std::size_t)K, '?');
    for (int j = 0; j < K; ++j) out[(std::size_t)j] = s[(std::size_t)pos[(std::size_t)j]];
    std::printf("%s\n", out.c_str());
    return 0;
}
