/* MONKK - Monkey King
   Max sum square sub-matrix: B = +1, T = -1, . = 0; answer clamped at 0.
*/
#include <cstdio>
#include <algorithm>
using namespace std;

static int ps[105][105];
static char buf[4096];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++) {
        int r, c;
        scanf("%d %d", &r, &c);
        if (r < 0) r = 0;
        if (c < 0) c = 0;
        if (r > 100) r = 100;
        if (c > 100) c = 100;
        fgets(buf, sizeof buf, stdin);   /* rest of the first line */
        for (int i = 0; i <= r; i++) ps[i][0] = 0;
        for (int j = 0; j <= c; j++) ps[0][j] = 0;
        for (int i = 1; i <= r; i++) {
            if (!fgets(buf, sizeof buf, stdin)) buf[0] = 0;
            int len = 0;
            while (buf[len] && buf[len] != '\n' && buf[len] != '\r') len++;
            for (int j = 1; j <= c; j++) {
                int v = 0;
                char ch = (j - 1 < len) ? buf[j - 1] : '.';
                if (ch == 'B') v = 1;
                else if (ch == 'T') v = -1;
                ps[i][j] = ps[i - 1][j] + ps[i][j - 1] - ps[i - 1][j - 1] + v;
            }
        }
        int best = 0;
        int L = min(r, c);
        for (int k = 1; k <= L; k++) {
            for (int i = k; i <= r; i++) {
                for (int j = k; j <= c; j++) {
                    int s = ps[i][j] - ps[i - k][j] - ps[i][j - k] + ps[i - k][j - k];
                    if (s > best) best = s;
                }
            }
        }
        printf("Case %d: %d\n", tc, best);
    }
    return 0;
}
