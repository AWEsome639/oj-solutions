#include <bits/stdc++.h>
using namespace std;

static vector<int> nxtUnvis;
static int findNext(int x) {
    int r = x;
    while (nxtUnvis[r] != r) r = nxtUnvis[r];
    while (nxtUnvis[x] != r) {
        int y = nxtUnvis[x];
        nxtUnvis[x] = r;
        x = y;
    }
    return r;
}

int main() {
    int m, Q;
    if (scanf("%d %d", &m, &Q) != 2) return 0;
    vector<int> P(m);
    int maxP = 0;
    for (int i = 0; i < m; i++) { scanf("%d", &P[i]); if (P[i] > maxP) maxP = P[i]; }
    vector<int> query(Q);
    int Nmax = 0;
    for (int i = 0; i < Q; i++) { scanf("%d", &query[i]); if (query[i] > Nmax) Nmax = query[i]; }
    if (Nmax == 0) {
        for (int i = 0; i < Q; i++) printf("0\n");
        return 0;
    }
    // if some prime is larger than all queries, every positive n can be cleared in one step
    if (maxP > Nmax) {
        for (int i = 0; i < Q; i++) printf("%d\n", query[i] > 0 ? 1 : 0);
        return 0;
    }
    sort(P.begin(), P.end());
    P.erase(unique(P.begin(), P.end()), P.end());
    // best[y] = largest allowed prime dividing y
    vector<int> best(Nmax + 1, 0);
    for (int p : P) {
        if (p > Nmax) continue;
        for (int y = p; y <= Nmax; y += p) best[y] = p;
    }
    vector<int> f(Nmax + 1, -1);
    f[0] = 0;
    nxtUnvis.resize(Nmax + 2);
    for (int i = 0; i <= Nmax + 1; i++) nxtUnvis[i] = i;
    vector<int> que(Nmax + 1);
    int head = 0, tail = 0;
    auto assignRange = [&](int l, int r, int d) {
        if (l > r) return;
        int x = findNext(l);
        while (x <= r) {
            f[x] = d;
            que[tail++] = x;
            int nx = findNext(x + 1);
            nxtUnvis[x] = nx;
            x = nx;
        }
    };
    // reachable from 0 in one step: 1 .. maxP-1
    assignRange(1, min(Nmax, maxP - 1), 1);
    while (head < tail) {
        int y = que[head++];
        int p = best[y];
        if (!p) continue;
        int r = y + p - 1;
        if (r > Nmax) r = Nmax;
        assignRange(y + 1, r, f[y] + 1);
    }
    for (int i = 0; i < Q; i++) {
        int v = query[i];
        if (f[v] < 0) printf("oo\n");
        else printf("%d\n", f[v]);
    }
    return 0;
}
