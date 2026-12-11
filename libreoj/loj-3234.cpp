#include <cstdio>
#include <cstring>
#include <string>

using namespace std;

/* C must be strictly smaller than B, so there is a first position p where
   it drops below: C[0..p-1] equals B, C[p] < B[p], the rest is free.
   A larger p always gives a larger C, so scan p from right to left and
   take the first feasible one; at p use the largest allowed digit, then
   fill the suffix greedily (largest digit first while keeping exactly k
   changed positions). */
static char A[100005], B[100005];
static int pre[100005];

static void bestSuffix(const char *a, int start, int n, int m, char *out) {
    for (int i = start; i < n; ++i) {
        int left = n - i;              /* positions left, including i */
        bool mustChange = (m == left);
        bool wantChange;
        if (a[i] != '9') wantChange = true;    /* changing gives 9, larger */
        else wantChange = false;               /* changing gives 8, smaller */
        bool ch = mustChange ? true : (m == 0 ? false : wantChange);
        if (ch) { out[i] = (a[i] == '9') ? '8' : '9'; --m; }
        else out[i] = a[i];
    }
    out[n] = '\0';
}

int main() {
    int t;
    scanf("%d", &t);
    string ans;
    char res[100005];
    while (t--) {
        int k;
        scanf("%s %s %d", A, B, &k);
        int n = (int)strlen(A);
        pre[0] = 0;
        for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + (A[i] != B[i] ? 1 : 0);

        int bestP = -1, bestDigit = -1;
        for (int p = n - 1; p >= 0; --p) {
            int used = pre[p];
            int left = n - 1 - p;      /* number of positions after p */
            int candDigit = -1, candM = -1;
            /* option 1: keep position p (needs A[p] < B[p]) */
            if (A[p] < B[p]) {
                int m = k - used;
                if (m >= 0 && m <= left) { candDigit = A[p] - '0'; candM = m; }
            }
            /* option 2: largest digit below B[p] that differs from A[p] */
            int d = B[p] - '0' - 1;
            if (d >= 0) {
                if (d == A[p] - '0') --d;
                if (d >= 0) {
                    int m = k - used - 1;
                    if (m >= 0 && m <= left && d > candDigit) { candDigit = d; candM = m; }
                }
            }
            if (candDigit >= 0) { bestP = p; bestDigit = candDigit; break; }
        }
        if (bestP < 0) { printf("-1\n"); continue; }
        int used = pre[bestP];
        for (int i = 0; i < bestP; ++i) res[i] = B[i];
        res[bestP] = (char)('0' + bestDigit);
        int m = k - used - (bestDigit != (A[bestP] - '0') ? 1 : 0);
        bestSuffix(A, bestP + 1, n, m, res);
        printf("%s\n", res);
    }
    return 0;
}
