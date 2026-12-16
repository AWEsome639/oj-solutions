#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 50005;
static const int BS = 300;
static const int INF = 1000000000;

struct Pr { int pos, val; };
static int n, q, nb;
static int a[MAXN];
static int bl[MAXN], br[MAXN], blen[MAXN], ball[MAXN];
static bool dirty[MAXN];
static Pr bpre[MAXN][34], bsuf[MAXN][34];
static int bpcnt[MAXN], bscnt[MAXN];
static int bestOr[MAXN / BS + 5][BS + 2];

static void rebuild(int b) {
    int L = bl[b], R = br[b];
    bpcnt[b] = 0; bscnt[b] = 0;
    int all = 0;
    for (int j = L; j <= R; j++) {
        int nx = all | a[j];
        if (nx != all) { all = nx; bpre[b][bpcnt[b]].pos = j; bpre[b][bpcnt[b]].val = all; bpcnt[b]++; }
    }
    ball[b] = all;
    int len = blen[b];
    int *f = bestOr[b];
    for (int j = 1; j <= len; j++) f[j] = 0;
    Pr h[40]; int top = 0;
    for (int j = L; j <= R; j++) {
        int aj = a[j];
        for (int k = 0; k < top; k++) h[k].val |= aj;
        h[top].pos = j; h[top].val = aj; top++;
        // compress: keep last of equal consecutive values
        int k = 0;
        for (int z = 0; z < top; z++) {
            if (z + 1 == top || h[z].val != h[z + 1].val) h[k++] = h[z];
        }
        top = k;
        for (int z = 0; z < top; z++) {
            int l = j - h[z].pos + 1;
            if (h[z].val > f[l]) f[l] = h[z].val;
        }
    }
    for (int j = 1; j <= len; j++) if (f[j] < f[j - 1]) f[j] = f[j - 1];
    for (int z = 0; z < top; z++) { bsuf[b][z] = h[z]; }
    bscnt[b] = top;
}

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    nb = (n + BS - 1) / BS;
    for (int b = 1; b <= nb; b++) {
        bl[b] = (b - 1) * BS + 1;
        br[b] = min(n, b * BS);
        blen[b] = br[b] - bl[b] + 1;
        dirty[b] = false;
        rebuild(b);
    }
    static Pr cur[40];
    string out;
    while (q--) {
        int op; scanf("%d", &op);
        if (op == 1) {
            int i, x; scanf("%d %d", &i, &x);
            a[i] = x;
            dirty[(i - 1) / BS + 1] = true;
        } else {
            int K; scanf("%d", &K);
            for (int b = 1; b <= nb; b++) if (dirty[b]) { rebuild(b); dirty[b] = false; }
            int res = INF;
            int top = 0;
            for (int b = 1; b <= nb; b++) {
                int len = blen[b];
                int *f = bestOr[b];
                if (f[len] >= K) {
                    int lo = 1, hi = len;
                    while (lo < hi) {
                        int mid = (lo + hi) >> 1;
                        if (f[mid] >= K) hi = mid; else lo = mid + 1;
                    }
                    if (lo < res) res = lo;
                }
                int pc = bpcnt[b];
                if (top > 0 && pc > 0) {
                    int y = 0;
                    for (int x = 0; x < top; x++) {
                        int hv = cur[x].val;
                        while (y < pc && (hv | bpre[b][y].val) < K) y++;
                        if (y < pc) {
                            int l = bpre[b][y].pos - cur[x].pos + 1;
                            if (l < res) res = l;
                        }
                    }
                }
                int all = ball[b];
                for (int x = 0; x < top; x++) cur[x].val |= all;
                int sc = bscnt[b];
                for (int z = 0; z < sc; z++) cur[top + z] = bsuf[b][z];
                top += sc;
                int k = 0;
                for (int z = 0; z < top; z++) {
                    if (z + 1 == top || cur[z].val != cur[z + 1].val) cur[k++] = cur[z];
                }
                top = k;
                if (res == 1) break;
            }
            out += to_string(res >= INF ? -1 : res);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
