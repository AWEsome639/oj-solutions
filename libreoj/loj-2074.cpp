// LOJ 2074 「JSOI2016」灯塔
// p_i = ceil( max_j (h_j - h_i + sqrt(|i-j|)) ); the j=i term makes it >= 0.
// Compute M_i = max_j (h_j + sqrt(|i-j|)).
// For j<i (and symmetrically j>i): kernel sqrt is concave, the matrix is
// supermodular, so the leftmost argmax is non-decreasing in i -> D&C opt.
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <algorithm>
using namespace std;

static const double NEG = -1e30;
int n;
static long long ho[100005];
static double Lft[100005], Rgt[100005];
static long long work[100005];

// i in [il,ir], opt(i) in [ol,orr]; valid j in [ol, min(orr, i-1)]
// leftmost argmax is non-decreasing in i.
static void dcLeft(int il, int ir, int ol, int orr) {
    if (il > ir) return;
    int mid = (il + ir) >> 1;
    int hi = min(orr, mid - 1);
    double best = NEG;
    int bestj = ol;
    for (int j = ol; j <= hi; j++) {
        double v = (double)work[j] + sqrt((double)(mid - j));
        if (v > best) { best = v; bestj = j; }
    }
    Lft[mid] = best;
    dcLeft(il, mid - 1, ol, bestj);
    dcLeft(mid + 1, ir, bestj, orr);
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) scanf("%lld", &ho[i]);
    for (int i = 1; i <= n; i++) Lft[i] = Rgt[i] = NEG;
    if (n >= 2) {
        for (int i = 1; i <= n; i++) work[i] = ho[i];
        dcLeft(2, n, 1, n);
        // reversed for right side
        for (int i = 1; i <= n; i++) work[i] = ho[n + 1 - i];
        static double tmp[100005];
        // reuse dcLeft by writing into a scratch: inline iterative version
        struct Frame { int il, ir, ol, orr; };
        static Frame st[4000];
        int top = 0;
        for (int i = 1; i <= n; i++) tmp[i] = NEG;
        st[top++] = Frame{2, n, 1, n};
        while (top > 0) {
            Frame f = st[--top];
            if (f.il > f.ir) continue;
            int mid = (f.il + f.ir) >> 1;
            int hi = min(f.orr, mid - 1);
            double best = NEG;
            int bestj = f.ol;
            for (int j = f.ol; j <= hi; j++) {
                double v = (double)work[j] + sqrt((double)(mid - j));
                if (v > best) { best = v; bestj = j; }
            }
            tmp[mid] = best;
            st[top++] = Frame{f.il, mid - 1, f.ol, bestj};
            st[top++] = Frame{mid + 1, f.ir, bestj, f.orr};
        }
        for (int t = 1; t <= n; t++) Rgt[n + 1 - t] = tmp[t];
    }
    for (int i = 1; i <= n; i++) {
        double M = (double)ho[i];
        if (Lft[i] > M) M = Lft[i];
        if (Rgt[i] > M) M = Rgt[i];
        double need = M - (double)ho[i];
        long long p = (long long)ceil(need - 1e-6);
        if (p < 0) p = 0;
        printf("%lld\n", p);
    }
    return 0;
}
