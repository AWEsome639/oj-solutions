// BZOJ P4521 [CQOI2016] Phone Number
// Count 11-digit numbers in [L,R] that
//   (a) contain at least 3 equal adjacent digits, and
//   (b) do not contain both 4 and 8.
// Digit DP: answer = f(R) - f(L-1).
#include <cstdio>
#include <cstring>

enum { LEN = 11 };

// freeCnt[rem][last][run][f4][f8][ok]
//   rem  : digits still to be filled freely
//   last : the digit placed just before the free suffix (0..9)
//   run  : length of the current run of equal digits, capped at 3
//   f4   : digit 4 already used
//   f8   : digit 8 already used
//   ok   : a run of at least 3 equal digits already appeared
static long long freeCnt[LEN + 1][10][4][2][2][2];

static void buildFree(void) {
    for (int last = 0; last < 10; ++last)
        for (int run = 1; run <= 3; ++run)
            for (int f4 = 0; f4 < 2; ++f4)
                for (int f8 = 0; f8 < 2; ++f8)
                    for (int ok = 0; ok < 2; ++ok)
                        freeCnt[0][last][run][f4][f8][ok] =
                            (ok && !(f4 && f8)) ? 1 : 0;

    for (int rem = 1; rem <= LEN; ++rem)
        for (int last = 0; last < 10; ++last)
            for (int run = 1; run <= 3; ++run)
                for (int f4 = 0; f4 < 2; ++f4)
                    for (int f8 = 0; f8 < 2; ++f8)
                        for (int ok = 0; ok < 2; ++ok) {
                            long long sum = 0;
                            for (int d = 0; d < 10; ++d) {
                                int nr = (d == last) ? (run < 3 ? run + 1 : 3) : 1;
                                int nok = ok || (nr == 3) ? 1 : 0;
                                sum += freeCnt[rem - 1][d][nr]
                                               [(f4 | (d == 4)) ? 1 : 0]
                                               [(f8 | (d == 8)) ? 1 : 0]
                                               [nok];
                            }
                            freeCnt[rem][last][run][f4][f8][ok] = sum;
                        }
}

static int dig[LEN];

// Number of valid phone numbers in [0, x].
static long long countLE(long long x) {
    if (x < 10000000000LL) return 0;   // fewer than 11 digits: none counted
    if (x >= 100000000000LL) x = 99999999999LL;  // input guarantees x < 10^11

    long long t = x;
    for (int i = LEN - 1; i >= 0; --i) { dig[i] = (int)(t % 10); t /= 10; }

    long long res = 0;
    int last = -1, run = 0, f4 = 0, f8 = 0, ok = 0;

    for (int pos = 0; pos < LEN; ++pos) {
        int lo = (pos == 0) ? 1 : 0;  // no leading zero
        for (int d = lo; d < dig[pos]; ++d) {
            int nr, nok;
            if (last < 0) { nr = 1; nok = 0; }
            else {
                nr = (d == last) ? (run < 3 ? run + 1 : 3) : 1;
                nok = (ok || nr == 3) ? 1 : 0;
            }
            res += freeCnt[LEN - pos - 1][d][nr]
                             [(f4 | (d == 4)) ? 1 : 0]
                             [(f8 | (d == 8)) ? 1 : 0]
                             [nok];
        }
        // follow the bound digit itself
        if (last < 0) { run = 1; ok = 0; }
        else {
            run = (dig[pos] == last) ? (run < 3 ? run + 1 : 3) : 1;
            ok = (ok || run == 3) ? 1 : 0;
        }
        last = dig[pos];
        if (last == 4) f4 = 1;
        if (last == 8) f8 = 1;
    }
    if (ok && !(f4 && f8)) ++res;  // x itself
    return res;
}

int main(void) {
    long long L, R;
    if (scanf("%lld %lld", &L, &R) != 2) return 0;
    buildFree();
    printf("%lld\n", countLE(R) - countLE(L - 1));
    return 0;
}
