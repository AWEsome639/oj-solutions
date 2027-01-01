// SAS003 - Apoorv Loves Primes
// P is the concatenation of x slices of A (prefix or suffix). We only need the
// number of primes inside each slice: keep prefix prime counts of A, then a
// prefix sum over the slices lets a query binary-search its slice and then
// binary-search the position of the k-th prime inside that slice.
#include <bits/stdc++.h>
using namespace std;

static const int LIM = 1000000;
static bool notPrime[LIM + 1];
static int A[100005];
static int preCnt[100005];      // preCnt[i] = primes among A[0..i-1]
static long long cum[100005];   // cum[j] = primes in slices 0..j-1
static int sl[100005], sr[100005];

int main() {
    notPrime[0] = notPrime[1] = true;
    for (int i = 2; i <= LIM; ++i) {
        if (!notPrime[i] && (long long)i * i <= LIM)
            for (long long j = (long long)i * i; j <= LIM; j += i) notPrime[j] = true;
    }
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &A[i]);
    preCnt[0] = 0;
    for (int i = 0; i < n; ++i) preCnt[i + 1] = preCnt[i] + (notPrime[A[i]] ? 0 : 1);
    int x;
    scanf("%d", &x);
    cum[0] = 0;
    for (int j = 0; j < x; ++j) {
        int b;
        scanf("%d", &b);
        int l, r;
        if (b < 0) { l = -b; r = n - 1; }
        else { l = 0; r = b; }
        sl[j] = l; sr[j] = r;
        cum[j + 1] = cum[j] + (preCnt[r + 1] - preCnt[l]);
    }
    long long total = cum[x];
    int q;
    scanf("%d", &q);
    for (int i = 0; i < q; ++i) {
        long long k;
        scanf("%lld", &k);
        if (k <= 0 || k > total) { puts("-1"); continue; }
        // smallest j with cum[j+1] >= k
        int lo = 0, hi = x - 1, j = 0;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            if (cum[mid + 1] >= k) { j = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        long long need = k - cum[j];
        int l = sl[j], r = sr[j];
        // smallest m in [l,r] with preCnt[m+1]-preCnt[l] >= need
        int a = l, b2 = r, m = r;
        while (a <= b2) {
            int mid = (a + b2) >> 1;
            if (preCnt[mid + 1] - preCnt[l] >= need) { m = mid; b2 = mid - 1; }
            else a = mid + 1;
        }
        printf("%d\n", A[m]);
    }
    return 0;
}
