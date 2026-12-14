#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static int N, M, R, S;
static ll C[20][20];
static int Q[20];
static ll A[20][20];
static ll best;
static ll lowBound;

static bool ok(ll lim) {
    if (lim < lowBound) return false;
    int l = 1;
    for (int tp = 0; tp <= S; tp++) {
        int r = l;
        while (r <= M) {
            bool can = true;
            for (int b = 0; b <= R; b++) {
                if (A[b][r] - A[b][l - 1] > lim) { can = false; break; }
            }
            if (!can) break;
            r++;
        }
        if (r == l) return false;          // even one column does not fit
        l = r;
        if (l > M) return true;
    }
    return false;
}

static void evaluate() {
    // build column prefix sums for each of the R+1 row bands
    for (int b = 0; b <= R; b++) {
        int top = Q[b] + 1, bot = Q[b + 1];
        A[b][0] = 0;
        for (int col = 1; col <= M; col++) {
            ll s = 0;
            for (int row = top; row <= bot; row++) s += C[row][col];
            A[b][col] = A[b][col - 1] + s;
        }
    }
    if (best == 0) return;
    if (!ok(best - 1)) return;
    ll lo = lowBound, hi = best - 1;
    while (lo < hi) {
        ll mid = (lo + hi) / 2;
        if (ok(mid)) hi = mid; else lo = mid + 1;
    }
    best = lo;
}

static void dfs(int x, int last) {
    if (best == 0 && x > R) return;
    if (x > R) { Q[R + 1] = N; evaluate(); return; }
    int hi = N - 1 - (R - x);
    for (int i = last + 1; i <= hi; i++) {
        Q[x] = i;
        dfs(x + 1, i);
    }
}

int main() {
    if (scanf("%d %d %d %d", &N, &M, &R, &S) != 4) return 0;
    ll total = 0;
    lowBound = 0;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= M; j++) {
            scanf("%lld", &C[i][j]);
            total += C[i][j];
            lowBound = max(lowBound, C[i][j]);
        }
    Q[0] = 0;
    best = total;
    dfs(1, 0);
    printf("%lld\n", best);
    return 0;
}
