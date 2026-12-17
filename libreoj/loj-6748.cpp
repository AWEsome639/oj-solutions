#include <bits/stdc++.h>
using namespace std;

static int n, m;
static int a[305];
static int markc[305];
static int sol[305][305];

static void work1(int l, int r) {
    if (l >= 1) for (int i = 1; i <= n; i += 2) sol[i][l] = 1;
    if (r <= m) for (int i = 1; i <= n; i += 2) sol[i][r] = 1;
    if (l == 0 && ((r - l) & 1)) l = -1;
    for (int j = l + 1; j < r; ++j) {
        int st = ((j - l) & 1) + 1;
        for (int k = 0; k < a[j]; ++k, st += 2) sol[st][j] = 1;
    }
}

static bool work2(int l, int r) {
    if (l >= 1) for (int i = 1; i <= n; i += 2) sol[i][l] = 1;
    if (r <= m) for (int i = 1; i <= n; i += 2) sol[i][r] = 1;
    for (int j = l + 1; j <= r - 1; ++j) {
        int bt, top;
        if ((j - l) & 1) { bt = n; top = 2; }
        else { bt = n - 1; top = 1; }
        int rem = a[j];
        for (int i = bt; rem > 0 && i >= 1 && sol[i][j - 1] != 1; i -= 2, --rem)
            sol[i][j] = 1;
        for (int i = top; rem > 0 && i <= n; i += 2, --rem)
            sol[i][j] = 1;
        if (rem > 0) return false;
    }
    for (int i = 1; i <= n; ++i)
        if (sol[i][r - 1] == 1 && sol[i][r] == 1) return false;
    return true;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int j = 1; j <= m; ++j) {
        scanf("%d", &a[j]);
        if (a[j] > (n + 1) / 2) { printf("No\n"); return 0; }
        if (a[j] == (n + 1) / 2) markc[j] = 1;
    }
    memset(sol, 0, sizeof(sol));
    if (n % 2 == 0) {
        for (int j = 1; j <= m; ++j) {
            for (int k = 0; k < a[j]; ++k) {
                if (j % 2 == 0) sol[2 * k + 1][j] = 1;
                else sol[2 * k + 2][j] = 1;
            }
        }
    } else {
        int las = 0;
        for (int j = 1; j <= m; ++j) {
            if (!markc[j]) continue;
            if (las == 0 || ((j - las) % 2 == 0)) work1(las, j);
            else {
                if (!work2(las, j)) { printf("No\n"); return 0; }
            }
            las = j;
        }
        if (las != m) work1(las, m + 1);
    }
    printf("Yes\n");
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) putchar(sol[i][j] ? '1' : '0');
        putchar('\n');
    }
    return 0;
}
