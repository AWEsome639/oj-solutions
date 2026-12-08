#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
static int g[18][12];
static int mxA, mxB, MAXQ;
// decompose x = c*2^a*3^b
static void dec(int x, int &a, int &b) {
    a = 0; b = 0;
    while (x % 2 == 0) { a++; x /= 2; }
    while (x % 3 == 0) { b++; x /= 3; }
}
int main() {
    int T; if (scanf("%d", &T) != 1) return 1;
    mxA = 16; mxB = 11;
    for (int qi = 0; qi < T; qi++) {
        int n, maxq; scanf("%d %d", &n, &maxq); MAXQ = maxq;
        static int st[30005];
        for (int i = 1; i <= n; i++) scanf("%d", &st[i]);
        // compute grundy over exponent grid
        static bool seen[4096];
        for (int a = 0; a <= mxA; a++) for (int b = 0; b <= mxB; b++) {
            memset(seen, 0, sizeof seen);
            for (int p = 1; p <= a; p++) {
                int qm = min(MAXQ, a / p);
                if (qm < 1) continue;
                int x = 0;
                for (int q = 1; q <= qm; q++) {
                    x ^= g[a - p*q][b];
                    seen[x] = true;
                }
            }
            for (int p = 1; p <= b; p++) {
                int qm = min(MAXQ, b / p);
                if (qm < 1) continue;
                int x = 0;
                for (int q = 1; q <= qm; q++) {
                    x ^= g[a][b - p*q];
                    seen[x] = true;
                }
            }
            int m = 0; while (seen[m]) m++;
            g[a][b] = m;
        }
        int xr = 0;
        for (int i = 1; i <= n; i++) if (st[i] == 0) { int a, b; dec(i, a, b); xr ^= g[a][b]; }
        printf("%s\n", xr ? "win" : "lose");
    }
    return 0;
}
