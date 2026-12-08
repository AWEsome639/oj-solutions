// LOJ 2078 「JSOI2016」无界单词
// A string S is unbordered if no proper prefix equals a suffix.
// Key decomposition: every bordered S has a unique shortest border of length m;
// then S = A X A with A unbordered (|A|=m), X arbitrary, and conversely.
// So with a fixed prefix P (length i):
//   U(l) = # unbordered strings of length l extending P, computed by
//   U(l) = 2^(l-i) - sum_{m<=l/2} (#strings extending P with shortest border m)
// where for m>=i the count is U(m)*2^(l-2m), and for m<i the A part is fixed.
// Then the K-th word is built greedily using U(N).
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
using namespace std;
typedef unsigned long long ull;
typedef unsigned __int128 u128;

static int N;
static u128 K;
static int pi_[70];
static char P[70];
static u128 pw2[70];

static u128 countUnbordered(int i) {
    static u128 U[70];
    U[i] = (i == 0) ? 1 : (pi_[i - 1] == 0 ? 1 : 0);
    for (int l = i + 1; l <= N; l++) {
        u128 total = pw2[l - i];
        u128 sub = 0;
        for (int m = 1; m <= l / 2; m++) {
            if (m >= i) {
                u128 a = U[m];
                if (a == 0) continue;
                sub += a * pw2[l - 2 * m];
            } else {
                if (pi_[m - 1] != 0) continue;
                if (i <= l - m) {
                    sub += pw2[l - m - i];
                } else {
                    int lim = i - (l - m);
                    bool ok = true;
                    for (int t = 0; t < lim; t++)
                        if (P[l - m + t] != P[t]) { ok = false; break; }
                    if (ok) sub += 1;
                }
            }
        }
        U[l] = total - sub;
    }
    return U[N];
}

static void print128(u128 x) {
    if (x == 0) { putchar('0'); return; }
    char buf[50]; int t = 0;
    while (x > 0) { buf[t++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (t > 0) putchar(buf[--t]);
}

int main() {
    pw2[0] = 1;
    for (int i = 1; i < 70; i++) pw2[i] = pw2[i - 1] * 2;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n; unsigned long long k;
        if (scanf("%d %llu", &n, &k) != 2) return 0;
        N = n;
        K = (u128)k;
        // total count with empty prefix
        memset(pi_, 0, sizeof(pi_));
        u128 total = countUnbordered(0);
        print128(total);
        putchar('\n');
        // greedy
        for (int pos = 0; pos < n; pos++) {
            bool fixed = false;
            for (int ch = 'a'; ch <= 'b'; ch++) {
                P[pos] = (char)ch;
                if (pos == 0) {
                    pi_[0] = 0;
                } else {
                    int j = pi_[pos - 1];
                    while (j > 0 && P[j] != ch) j = pi_[j - 1];
                    if (P[j] == ch) j++;
                    pi_[pos] = j;
                }
                u128 cnt = countUnbordered(pos + 1);
                if (K > cnt) {
                    K -= cnt;
                } else {
                    fixed = true;
                    break;
                }
            }
            if (!fixed) break; // should not happen (K valid)
        }
        P[n] = '\0';
        puts(P);
    }
    return 0;
}
