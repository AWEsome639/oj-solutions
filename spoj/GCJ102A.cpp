/* GCJ102A - "Elegant diamond" enhancement.
   A size-k diamond is a part of a size-K diamond if there are offsets Y (lines)
   and X (characters) tying every original digit to an equal digit of the result.
   Digits of a size-s diamond occupy columns |s-i| + 2*(j-1) on line i, so exact
   column equality forces each line's digit index shift D(i) = (X - delta(i))/2
   with delta(i) = |K-(i+Y)| - |k-i|; all delta must share one parity.
   Elegance = horizontal + vertical mirror symmetry, so only pairs that touch
   each other inside the covered band can conflict.  Cost is K*K - k*k and we
   report the smallest feasible K. */
#include <cstdio>
#include <string>
#include <vector>
#include <iostream>
using namespace std;

static const int MAXK = 210;

int k;
static int nLines;                      /* 2k-1 */
static vector<int> orig[2 * MAXK];
static int cntO[2 * MAXK], startO[2 * MAXK];
static int delta[2 * MAXK], add[2 * MAXK], cntR[2 * MAXK];

static inline int absI(int v) { return v < 0 ? -v : v; }

/* vertical pairs do not depend on the shift D */
static bool verticalOk(int K, int Y) {
    int lo = Y + 1, hi = Y + nLines;
    for (int m = lo; m <= hi; m++) {
        int m2 = 2 * K - m;
        if (m2 <= m || m2 > hi) continue;         /* only check once, both covered */
        int i = m - Y, i2 = m2 - Y;
        int shift = add[i] - add[i2];
        int n = cntO[i];
        const int *a = &orig[i][0];
        const int *b = &orig[i2][0];
        int nb = cntO[i2];
        for (int j = 1; j <= n; j++) {
            int j2 = j + shift;
            if (j2 < 1 || j2 > nb) continue;
            if (a[j - 1] != b[j2 - 1]) return false;
        }
    }
    return true;
}

/* horizontal pairs inside one line, shift D dependent */
static bool horizontalOk(int K, int Y, int D) {
    int lo = Y + 1, hi = Y + nLines;
    for (int m = lo; m <= hi; m++) {
        int i = m - Y;
        int dd = D + add[i];
        int c = cntR[i];
        int n = cntO[i];
        const int *a = &orig[i][0];
        for (int j = 1; j <= n; j++) {
            int idx = j + dd;
            int mirror = c + 1 - idx;
            int j2 = mirror - dd;
            if (j2 < 1 || j2 > n) continue;
            if (a[j - 1] != a[j2 - 1]) return false;
        }
    }
    return true;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string line;
    getline(cin, line);
    for (int tc = 1; tc <= T; tc++) {
        int kk = 0;
        if (scanf("%d", &kk) != 1) return 0;
        k = kk;
        nLines = 2 * k - 1;
        getline(cin, line);
        for (int i = 1; i <= nLines; i++) {
            cntO[i] = k - absI(k - i);
            startO[i] = absI(k - i);
            orig[i].clear();
            for (int guard = 0; guard < 8; guard++) {
                if (!getline(cin, line)) { line.clear(); break; }
                bool any = false;
                for (size_t p = 0; p < line.size(); p++)
                    if (line[p] >= '0' && line[p] <= '9') { any = true; break; }
                if (any) break;
            }
            for (size_t p = 0; p < line.size(); p++)
                if (line[p] >= '0' && line[p] <= '9') orig[i].push_back(line[p] - '0');
            orig[i].resize(cntO[i]);
        }
        int answer = -1;
        int kmax = 4 * k - 1;
        for (int K = k; K <= kmax && answer < 0; K++) {
            for (int Y = 0; Y + nLines <= 2 * K - 1 && answer < 0; Y++) {
                int par = -1;
                bool parityOk = true;
                for (int i = 1; i <= nLines; i++) {
                    int d = absI(K - (i + Y)) - startO[i];
                    delta[i] = d;
                    int p = d & 1;
                    if (par < 0) par = p;
                    else if (p != par) { parityOk = false; break; }
                }
                if (!parityOk) continue;
                /* add[i] = (delta[1]-delta[i])/2, shift on line i is D + add[i] */
                int d0 = 0;
                for (int i = 1; i <= nLines; i++) {
                    add[i] = (delta[1] - delta[i]) / 2;
                    if (-add[i] > d0) d0 = -add[i];
                }
                if (delta[1] < 0) {
                    int need = (-delta[1] + 1) / 2;
                    if (need > d0) d0 = need;
                }
                int dFit = 1 << 30;
                for (int i = 1; i <= nLines; i++) {
                    int c = K - absI(K - (i + Y));
                    cntR[i] = c;
                    int room = c - cntO[i] - add[i];
                    if (room < dFit) dFit = room;
                }
                if (dFit < d0) continue;
                if (!verticalOk(K, Y)) continue;
                for (int D = d0; D <= dFit; D++) {
                    if (horizontalOk(K, Y, D)) { answer = K * K - k * k; break; }
                }
            }
        }
        if (answer < 0) answer = (4 * k - 1) * (4 * k - 1) - k * k;
        printf("Case #%d: %d\n", tc, answer);
    }
    return 0;
}
