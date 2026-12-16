#include <bits/stdc++.h>

static char str[500005];
static int zval[500005];
static int par[500005];
static int bucket[500005];
static int order[500005];

/* find the largest still alive index that is <= x */
static int findRoot(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != r) {
        int nx = par[x];
        par[x] = r;
        x = nx;
    }
    return r;
}

int main() {
    if (scanf("%s", str + 1) != 1) return 0;
    int n = (int)strlen(str + 1);

    /* Z-function, 1-indexed, z[1] = n */
    zval[1] = n;
    int boxL = 1, boxR = 1;
    for (int i = 2; i <= n; ++i) {
        if (i <= boxR) {
            int t = zval[i - boxL + 1];
            int lim = boxR - i + 1;
            zval[i] = t < lim ? t : lim;
        } else {
            zval[i] = 0;
        }
        while (i + zval[i] <= n && str[1 + zval[i]] == str[i + zval[i]]) ++zval[i];
        if (i + zval[i] - 1 > boxR) {
            boxL = i;
            boxR = i + zval[i] - 1;
        }
    }

    /* counting sort positions by z value, ascending */
    for (int v = 0; v <= n; ++v) bucket[v] = 0;
    for (int i = 1; i <= n; ++i) ++bucket[zval[i]];
    int acc = 0;
    for (int v = 0; v <= n; ++v) {
        int c = bucket[v];
        bucket[v] = acc;
        acc += c;
    }
    for (int i = 1; i <= n; ++i) order[bucket[zval[i]]++] = i;
    /* restore the start offset of every bucket */
    acc = 0;
    for (int v = 0; v <= n; ++v) {
        int c = bucket[v] - acc;
        bucket[v] = acc;
        acc += c;
    }

    /* positions with z >= 1 are alive; each alive index points to itself */
    par[0] = 0;
    for (int i = 1; i <= n; ++i) par[i] = i;
    for (int i = 1; i <= n; ++i) {
        if (zval[i] < 1) par[i] = findRoot(i - 1);
    }

    int answer = n;
    for (int L = 1; L <= n; ++L) {
        /* positions with z == L-1 are no longer usable for length L */
        for (int k = bucket[L - 1]; k < bucket[L]; ++k) {
            int p = order[k];
            par[p] = findRoot(p - 1);
        }

        /* the last position can only be covered by a stamp starting at n-L+1 */
        if (zval[n - L + 1] < L) continue;

        int covered = L;          /* [1, covered] is already printed */
        bool ok = true;
        while (covered < n) {
            int p = findRoot(covered + 1);   /* rightmost usable start <= covered+1 */
            if (p == 0 || p < covered - L + 2) { ok = false; break; }
            covered = p + L - 1;
        }
        if (ok) { answer = L; break; }
    }

    printf("%d\n", answer);
    return 0;
}
