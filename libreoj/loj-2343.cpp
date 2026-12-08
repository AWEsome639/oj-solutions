// LOJ #2343 "JOI 2016 Final" Stamp Rally 2  (apiId = 2343, displayId = 2343)
// checker = lines, judgeInfo.fileIo = empty  =>  standard stdin/stdout, NO freopen.
//
// MODEL (as confirmed by official sample 1 which spells out "JJOIOI"):
//   We count unordered-in-nothing triples of distinct shops (i<j<k) of the final
//   street whose stamp types are J, O, I in that order.  We may insert ONE new
//   shop (any of the 3 types) at any of the N+1 slots: before shop 1, between
//   shop p and p+1, or after shop N.  Maximise the number of such triples.
//
// DERIVATION
//   Let s[0..N-1] be the original types.  Insert after position p (0<=p<=N):
//   "before" = indices [0,p) and "after" = indices [p,N).
//   Every triple either avoids the new shop (count = base) or uses it exactly
//   once, in one of three roles:
//     new shop is J -> the O and the I lie in "after":
//                      need OI[p] = #{(j,k): p<=j<k, s[j]=O, s[k]=I}
//     new shop is O -> the J lies before and the I after:
//                      preJ[p] * sufI[p]
//     new shop is I -> the J and the O both lie before:
//                      JO[p] = #{(i,j): i<j<p, s[i]=J, s[j]=O}
//   These three sets are disjoint (the new shop plays exactly one role), so
//     score(p) = base + max(OI[p], preJ[p]*sufI[p], JO[p])
//   and the answer is max over p of score(p) (the type is chosen freely).
//
// PREFIX/SUFFIX RECURRENCES  (all O(N))
//   preJ[0]=0;        preJ[p+1] = preJ[p] + [s[p]=='J']
//   JO[0]=0;          JO[p+1]   = JO[p]   + ([s[p]=='O'] ? preJ[p] : 0)
//   sufI[N]=0;        sufI[p]   = sufI[p+1] + [s[p]=='I']
//   OI[N]=0;          OI[p]     = OI[p+1] + ([s[p]=='O'] ? sufI[p+1] : 0)
//   base = sum over j with s[j]=='O' of preJ[j] * sufI[j+1]
//
// OVERFLOW (the trap behind the sub-50% AC rate)
//   preJ[p]*sufI[p] can reach 1e5*1e5 = 1e10 > 2^31-1, and the answer itself is
//   at most C(N+1,3) ~ 1.67e14.  Everything below is long long (64-bit).
//     bound check: 1e5^3 = 1e15 < 9.22e18 = LLONG_MAX, no __int128 needed.
//
// COMPLEXITY: O(N) time, O(N) memory (N <= 1e5, timeLimit 1000 ms).
#include <cstdio>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;
static char s[MAXN];
static int preJ[MAXN], sufI[MAXN];
static long long JO[MAXN], OI[MAXN];

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    if (scanf("%s", s) != 1) return 0;

    preJ[0] = 0;
    for (int p = 0; p < N; ++p) preJ[p + 1] = preJ[p] + (s[p] == 'J' ? 1 : 0);

    JO[0] = 0;
    for (int p = 0; p < N; ++p) {
        JO[p + 1] = JO[p];
        if (s[p] == 'O') JO[p + 1] += preJ[p];
    }

    sufI[N] = 0;
    for (int p = N - 1; p >= 0; --p) sufI[p] = sufI[p + 1] + (s[p] == 'I' ? 1 : 0);

    OI[N] = 0;
    for (int p = N - 1; p >= 0; --p) {
        OI[p] = OI[p + 1];
        if (s[p] == 'O') OI[p] += sufI[p + 1];
    }

    long long base = 0;
    for (int j = 0; j < N; ++j)
        if (s[j] == 'O') base += (long long)preJ[j] * (long long)sufI[j + 1];

    long long ans = 0;
    for (int p = 0; p <= N; ++p) {
        long long best = OI[p];                                  // new shop = J
        long long mid = (long long)preJ[p] * (long long)sufI[p];  // new shop = O
        if (mid > best) best = mid;
        if (JO[p] > best) best = JO[p];                           // new shop = I
        long long score = base + best;
        if (score > ans) ans = score;
    }
    printf("%lld\n", ans);
    return 0;
}
