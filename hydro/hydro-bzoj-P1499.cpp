/* Hydro bzoj-P1499 / BZOJ 1499  [NOI2005] Gui Li Hua Er Zi (waltz)
 *
 * A piano sits on cell (X,Y) of an N x M board; '.' is empty, 'x' is
 * furniture.  Time is split into K consecutive intervals [s_i,t_i]; during
 * the i-th one the ship tilts towards d_i (1 north, 2 south, 3 west,
 * 4 east).  In every single time step the piano slides one cell towards
 * d_i, or the angel uses magic so that it stays.  Sliding into furniture
 * or off the board is forbidden.  Maximise the total number of slid cells.
 *
 * dp[i][j] after the intervals processed so far = max slid cells while
 * standing on (i,j).  For one interval of length L a move of k <= L cells
 * is legal iff every cell in between is empty, hence
 *   east : ndp[i][j] = j + max over j' in [j-L , j  ] of (dp[i][j'] - j')
 *   west : ndp[i][j] =      max over j' in [j   , j+L] of (dp[i][j'] + j') - j
 *   north: ndp[i][j] =      max over i' in [i   , i+L] of (dp[i'][j] + i') - i
 *   south: ndp[i][j] = i + max over i' in [i-L , i  ] of (dp[i'][j] - i')
 * Each is a sliding-window maximum, so a monotone deque gives O(1) per
 * cell.  Furniture resets the window: the piano cannot pass it.
 *
 * Overall O(N*M*K) time, O(N*M) memory.  dp values never exceed T <= 40000.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

const int MAXD = 205;
const int NEG = -1000000000;

int N, M, X, Y, K;
char grid[MAXD][MAXD];
int bufA[MAXD * MAXD], bufB[MAXD * MAXD];
int dq[MAXD];

/* Deque dominance test on the window keys.  Keys here are tiny, but the
 * comparison is done in __int128 so that any widened bound stays exact. */
inline bool keyAtLeast(long long a, long long b) {
    return (__int128)a >= (__int128)b;
}

/* First token of the file.  Some old BZOJ data files carry the literal
 * word "Uncompress" in front of the real (still plain) data; a numeric
 * token is the first number itself.  On clean data this costs one atoi. */
bool readHead() {
    char tok[64];
    if (scanf("%63s", tok) != 1) return false;
    if (strncmp(tok, "Uncompress", 10) == 0) {
        char tail = tok[10];
        if (tail != '\0') {
            N = atoi(tok + 10);
            if (scanf("%d", &M) != 1) return false;
        } else if (scanf("%d %d", &N, &M) != 2) {
            return false;
        }
    } else {
        N = atoi(tok);
        if (scanf("%d", &M) != 1) return false;
    }
    return true;
}

}  // namespace

int main() {
    if (!readHead()) return 0;
    if (scanf("%d %d %d", &X, &Y, &K) != 3) return 0;
    for (int i = 1; i <= N; ++i) {
        char row[MAXD];
        if (scanf("%204s", row) != 1) return 0;
        for (int j = 1; j <= M; ++j) grid[i][j] = row[j - 1];
    }

    const int W = M + 2;
    int *f = bufA, *g = bufB;
    for (int t = 0; t < MAXD * MAXD; ++t) f[t] = NEG;
    f[X * W + Y] = 0;

    for (int it = 0; it < K; ++it) {
        int s = 0, t = 0, d = 0;
        if (scanf("%d %d %d", &s, &t, &d) != 3) return 0;
        int len = t - s + 1;
        if (len < 0) len = 0;
        for (int i = 0; i <= N + 1; ++i)
            for (int j = 0; j <= M + 1; ++j) g[i * W + j] = NEG;

        if (d == 4) {                     /* east: rows, j increasing */
            for (int i = 1; i <= N; ++i) {
                int head = 0, tail = 0;
                for (int j = 1; j <= M; ++j) {
                    if (grid[i][j] == 'x') { head = tail = 0; continue; }
                    int cur = f[i * W + j];
                    if (cur > NEG / 2) {
                        long long key = (long long)cur - j;
                        while (tail > head) {
                            int b = dq[tail - 1];
                            long long k2 = (long long)f[i * W + b] - b;
                            if (keyAtLeast(key, k2)) --tail; else break;
                        }
                        dq[tail++] = j;
                    }
                    while (tail > head && dq[head] < j - len) ++head;
                    if (tail > head) {
                        int b = dq[head];
                        g[i * W + j] = (int)((long long)f[i * W + b] - b + j);
                    }
                }
            }
        } else if (d == 3) {              /* west: rows, j decreasing */
            for (int i = 1; i <= N; ++i) {
                int head = 0, tail = 0;
                for (int j = M; j >= 1; --j) {
                    if (grid[i][j] == 'x') { head = tail = 0; continue; }
                    int cur = f[i * W + j];
                    if (cur > NEG / 2) {
                        long long key = (long long)cur + j;
                        while (tail > head) {
                            int b = dq[tail - 1];
                            long long k2 = (long long)f[i * W + b] + b;
                            if (keyAtLeast(key, k2)) --tail; else break;
                        }
                        dq[tail++] = j;
                    }
                    while (tail > head && dq[head] > j + len) ++head;
                    if (tail > head) {
                        int b = dq[head];
                        g[i * W + j] = (int)((long long)f[i * W + b] + b - j);
                    }
                }
            }
        } else if (d == 1) {              /* north: columns, i decreasing */
            for (int j = 1; j <= M; ++j) {
                int head = 0, tail = 0;
                for (int i = N; i >= 1; --i) {
                    if (grid[i][j] == 'x') { head = tail = 0; continue; }
                    int cur = f[i * W + j];
                    if (cur > NEG / 2) {
                        long long key = (long long)cur + i;
                        while (tail > head) {
                            int b = dq[tail - 1];
                            long long k2 = (long long)f[b * W + j] + b;
                            if (keyAtLeast(key, k2)) --tail; else break;
                        }
                        dq[tail++] = i;
                    }
                    while (tail > head && dq[head] > i + len) ++head;
                    if (tail > head) {
                        int b = dq[head];
                        g[i * W + j] = (int)((long long)f[b * W + j] + b - i);
                    }
                }
            }
        } else {                          /* south: columns, i increasing */
            for (int j = 1; j <= M; ++j) {
                int head = 0, tail = 0;
                for (int i = 1; i <= N; ++i) {
                    if (grid[i][j] == 'x') { head = tail = 0; continue; }
                    int cur = f[i * W + j];
                    if (cur > NEG / 2) {
                        long long key = (long long)cur - i;
                        while (tail > head) {
                            int b = dq[tail - 1];
                            long long k2 = (long long)f[b * W + j] - b;
                            if (keyAtLeast(key, k2)) --tail; else break;
                        }
                        dq[tail++] = i;
                    }
                    while (tail > head && dq[head] < i - len) ++head;
                    if (tail > head) {
                        int b = dq[head];
                        g[i * W + j] = (int)((long long)f[b * W + j] - b + i);
                    }
                }
            }
        }

        int *tmp = f; f = g; g = tmp;
    }

    int ans = 0;
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= M; ++j)
            if (f[i * W + j] > ans) ans = f[i * W + j];
    printf("%d\n", ans);
    return 0;
}
