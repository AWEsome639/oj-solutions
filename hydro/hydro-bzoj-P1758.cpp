#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const double NEGINF = -1e30;

static int n, L, U;
static int head[MAXN], enxt[2 * MAXN], eto[2 * MAXN], eval[2 * MAXN], ecnt;

static void addEdge(int u, int v, int w) {
    ++ecnt;
    eto[ecnt] = v;
    eval[ecnt] = w;
    enxt[ecnt] = head[u];
    head[u] = ecnt;
}

static bool dead[MAXN];
static int sub[MAXN], parOf[MAXN], comp[MAXN];
static double mx[MAXN], bst[MAXN];
static int qnode[MAXN], qpar[MAXN], qdep[MAXN];
static double qdist[MAXN];
static int roots[MAXN];
static int dq[MAXN];

static bool check(double lam) {
    for (int i = 1; i <= n; ++i) dead[i] = false;
    for (int d = 0; d <= n; ++d) mx[d] = NEGINF;

    int sp = 0;
    roots[sp++] = 1;
    while (sp > 0) {
        int root = roots[--sp];
        if (dead[root]) continue;

        int cnt = 0;
        comp[cnt++] = root;
        parOf[root] = 0;
        for (int i = 0; i < cnt; ++i) {
            int u = comp[i];
            for (int e = head[u]; e; e = enxt[e]) {
                int v = eto[e];
                if (v == parOf[u] || dead[v]) continue;
                parOf[v] = u;
                comp[cnt++] = v;
            }
        }
        for (int i = 0; i < cnt; ++i) sub[comp[i]] = 1;
        for (int i = cnt - 1; i >= 1; --i) sub[parOf[comp[i]]] += sub[comp[i]];

        int center = root;
        while (true) {
            int heavy = 0;
            for (int e = head[center]; e; e = enxt[e]) {
                int v = eto[e];
                if (dead[v]) continue;
                if (parOf[v] == center && sub[v] * 2 > cnt) {
                    heavy = v;
                    break;
                }
            }
            if (!heavy) break;
            center = heavy;
        }

        bool found = false;
        if (cnt - 1 >= L) {
            int maxd = 0;
            mx[0] = 0.0;
            for (int e0 = head[center]; e0 && !found; e0 = enxt[e0]) {
                int v0 = eto[e0];
                if (dead[v0]) continue;
                double w0 = (double)eval[e0] - lam;
                int sp2 = 1;
                qnode[0] = v0;
                qpar[0] = center;
                qdep[0] = 1;
                qdist[0] = w0;
                int cd = 1;
                bst[1] = w0;
                while (sp2 > 0) {
                    --sp2;
                    int u = qnode[sp2];
                    int p = qpar[sp2];
                    int d = qdep[sp2];
                    double dd = qdist[sp2];
                    if (dd > bst[d]) bst[d] = dd;
                    if (d >= U) continue;
                    for (int e = head[u]; e; e = enxt[e]) {
                        int v = eto[e];
                        if (v == p || dead[v]) continue;
                        int nd = d + 1;
                        if (nd > cd) {
                            cd = nd;
                            bst[nd] = NEGINF;
                        }
                        qnode[sp2] = v;
                        qpar[sp2] = u;
                        qdep[sp2] = nd;
                        qdist[sp2] = dd + ((double)eval[e] - lam);
                        ++sp2;
                    }
                }

                int qh = 0, qt = 0, pushed = -1;
                for (int d1 = cd; d1 >= 1; --d1) {
                    int lb = L - d1, ub = U - d1;
                    if (ub > maxd) ub = maxd;
                    if (lb < 0) lb = 0;
                    if (lb > ub) continue;
                    while (pushed < ub) {
                        ++pushed;
                        double val = mx[pushed];
                        if (val > NEGINF * 0.5) {
                            while (qt > qh && mx[dq[qt - 1]] <= val) --qt;
                            dq[qt++] = pushed;
                        }
                    }
                    while (qt > qh && dq[qh] < lb) ++qh;
                    if (qt > qh && bst[d1] + mx[dq[qh]] >= 0.0) {
                        found = true;
                        break;
                    }
                }

                for (int d = 1; d <= cd; ++d) {
                    if (bst[d] > mx[d]) mx[d] = bst[d];
                    bst[d] = NEGINF;
                }
                if (cd > maxd) maxd = cd;
            }
            for (int d = 0; d <= maxd; ++d) mx[d] = NEGINF;
            if (found) return true;
        }

        dead[center] = true;
        for (int e = head[center]; e; e = enxt[e]) {
            int v = eto[e];
            if (!dead[v]) roots[sp++] = v;
        }
    }
    return false;
}

static int bfsFar(int s) {
    for (int i = 1; i <= n; ++i) sub[i] = -1;
    int qh = 0, qt = 0;
    comp[qt++] = s;
    sub[s] = 0;
    int far = s;
    while (qh < qt) {
        int u = comp[qh++];
        if (sub[u] > sub[far]) far = u;
        for (int e = head[u]; e; e = enxt[e]) {
            int v = eto[e];
            if (sub[v] < 0) {
                sub[v] = sub[u] + 1;
                comp[qt++] = v;
            }
        }
    }
    return far;
}

static int readInt() {
    int c = getchar();
    while (c != EOF && (c < '0' || c > '9') && c != '-') c = getchar();
    if (c == EOF) return 0;
    int sign = 1;
    if (c == '-') {
        sign = -1;
        c = getchar();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x * sign;
}

int main() {
    n = readInt();
    if (n <= 1) return 0;
    L = readInt();
    U = readInt();
    if (L < 1) L = 1;
    if (U > n - 1) U = n - 1;
    double hi = 0.0;
    for (int i = 1; i < n; ++i) {
        int a = readInt();
        int b = readInt();
        int w = readInt();
        addEdge(a, b, w);
        addEdge(b, a, w);
        if ((double)w > hi) hi = (double)w;
    }
    if (L > U) L = U;

    int fx = bfsFar(1);
    int fy = bfsFar(fx);
    int diam = sub[fy];
    if (diam < L) {
        printf("0.000\n");
        return 0;
    }
    if (U > diam) U = diam;

    double lo = 0.0;
    for (int it = 0; it < 40; ++it) {
        double mid = (lo + hi) * 0.5;
        if (check(mid))
            lo = mid;
        else
            hi = mid;
    }
    printf("%.3f\n", lo);
    return 0;
}
