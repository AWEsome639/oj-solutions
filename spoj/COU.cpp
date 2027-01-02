/* COU - Counter-Smack
   Operate on char string: P = win (+1), N = lose (-1).
   Abandoning a game gives -1 and bans the next 2^k games (k = previous abandons).
   f[k][i] = best score from game i onward, having abandoned k games already.
*/
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 200005;
static const int K = 19;
static char s[MAXN];
static int f[K + 1][MAXN + 2];

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        scanf("%s", s);
        int n = (int)strlen(s);
        for (int k = 0; k <= K; k++) f[k][n + 1] = 0;
        for (int i = n; i >= 1; i--) {
            int sc = (s[i - 1] == 'P') ? 1 : -1;
            for (int k = 0; k <= K; k++) {
                int best = sc + f[k][i + 1];
                int banLen;
                if (k >= 18) banLen = n + 1; else banLen = 1 << k;
                long long nxt = (long long)i + 1 + banLen;
                int after = (nxt > n + 1) ? 0 : f[(k + 1 <= K) ? k + 1 : K][(int)nxt];
                int alt = -1 + after;
                if (alt > best) best = alt;
                f[k][i] = best;
            }
        }
        printf("%d\n", f[0][1]);
    }
    return 0;
}
