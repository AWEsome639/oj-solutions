#include <bits/stdc++.h>
using namespace std;

static unsigned char ok3[150][150][150];
static unsigned char sq3[150 * 150 * 150];
static int P, Q, R;

inline int getCell(int mode, int h, int a, int b) {
    if (mode == 0) return ok3[a][b][h];
    if (mode == 1) return ok3[h][a][b];
    return ok3[a][h][b];
}

long long solveMode(int mode, int H, int A, int B) {
    vector<int> prev(B, 0), cur(B, 0);
    for (int h = 0; h < H; ++h) {
        fill(prev.begin(), prev.end(), 0);
        for (int a = 0; a < A; ++a) {
            for (int b = 0; b < B; ++b) {
                if (getCell(mode, h, a, b)) {
                    int v = 0;
                    if (a > 0 && b > 0) {
                        v = prev[b];
                        if (cur[b - 1] < v) v = cur[b - 1];
                        if (prev[b - 1] < v) v = prev[b - 1];
                    }
                    cur[b] = v + 1;
                } else {
                    cur[b] = 0;
                }
                sq3[((size_t)h * A + a) * B + b] = (unsigned char)cur[b];
            }
            prev.swap(cur);
        }
    }
    long long best = 0;
    int sh[155], ss[155];
    for (int a = 0; a < A; ++a) {
        for (int b = 0; b < B; ++b) {
            int top = 0;
            for (int h = 0; h <= H; ++h) {
                int curh = (h < H) ? (int)sq3[((size_t)h * A + a) * B + b] : 0;
                int start = h;
                while (top > 0 && sh[top - 1] >= curh) {
                    long long area = (long long)sh[top - 1] * (h - ss[top - 1]);
                    if (area > best) best = area;
                    start = ss[top - 1];
                    --top;
                }
                if (curh > 0) {
                    sh[top] = curh;
                    ss[top] = start;
                    ++top;
                }
            }
        }
    }
    return best;
}

int main() {
    if (scanf("%d %d %d", &P, &Q, &R) != 3) return 0;
    if (P <= 0 || Q <= 0 || R <= 0) { printf("0\n"); return 0; }
    for (int y = 0; y < Q; ++y) {
        for (int x = 0; x < P; ++x) {
            char s[155];
            scanf("%s", s);
            for (int z = 0; z < R; ++z) ok3[x][y][z] = (unsigned char)(s[z] == 'N');
        }
    }
    long long best = 0;
    // height along z, base x-y
    best = max(best, solveMode(0, R, P, Q));
    // height along x, base y-z
    best = max(best, solveMode(1, P, Q, R));
    // height along y, base x-z
    best = max(best, solveMode(2, Q, P, R));
    printf("%lld\n", 4 * best);
    return 0;
}
