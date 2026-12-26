#include <bits/stdc++.h>
using namespace std;
static const int MAXV = 100000;
static const int MAXN = 100000 + 5;

static int a[MAXN], cnt[MAXV + 1];
static bitset<MAXV + 1> now, rnow;

struct Query { int l, r, op, x; };
static Query qs[MAXN];
static vector<int> smallQ[400];
static vector<vector<pair<int, int> > > divPairs(MAXV + 1);

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    for (int d = 1; d * d <= MAXV; d++) {
        for (int v = d * d; v <= MAXV; v += d) divPairs[v].push_back(make_pair(d, v / d));
    }
    vector<char> ans(m, 0);
    const int B = 320;
    vector<int> moList; moList.reserve(m);
    for (int i = 0; i < m; i++) {
        int op, l, r, x;
        scanf("%d %d %d %d", &op, &l, &r, &x);
        qs[i] = {l, r, op, x};
        if (op == 4) {
            if (x == 0) { ans[i] = 0; continue; }
            if (x == 1) { ans[i] = 1; continue; }
            if (x < B) { smallQ[x].push_back(i); continue; }
            if (x > MAXV) { ans[i] = 0; continue; }
        }
        if (op == 2 && x > MAXV) { ans[i] = 0; continue; }
        if (op == 1 && x > MAXV) { ans[i] = 0; continue; }
        moList.push_back(i);
    }
    // small quotient queries offline per x
    vector<int> last(MAXV + 1, 0), best(n + 1, 0);
    for (int x = 2; x < B; x++) {
        if (smallQ[x].empty()) continue;
        fill(last.begin(), last.end(), 0);
        int curMax = 0;
        for (int r = 1; r <= n; r++) {
            int v = a[r];
            if (v % x == 0) {
                int u = v / x;
                if (last[u] > curMax) curMax = last[u];
            }
            long long u2 = 1LL * v * x;
            if (u2 <= MAXV) {
                if (last[(int)u2] > curMax) curMax = last[(int)u2];
            }
            last[v] = r;
            best[r] = curMax;
        }
        for (size_t j = 0; j < smallQ[x].size(); j++) {
            int qi = smallQ[x][j];
            ans[qi] = (best[qs[qi].r] >= qs[qi].l) ? 1 : 0;
        }
    }
    // Mo's algorithm on remaining queries
    if (!moList.empty()) {
        int block = (int)sqrt((double)n) + 1;
        sort(moList.begin(), moList.end(), [&](int i, int j) {
            int bi = qs[i].l / block, bj = qs[j].l / block;
            if (bi != bj) return bi < bj;
            return (bi & 1) ? qs[i].r < qs[j].r : qs[i].r > qs[j].r;
        });
        int L = 1, R = 0;
        auto add = [&](int v) {
            if (cnt[v]++ == 0) { now[v] = 1; rnow[MAXV - v] = 1; }
        };
        auto del = [&](int v) {
            if (--cnt[v] == 0) { now[v] = 0; rnow[MAXV - v] = 0; }
        };
        for (size_t idx = 0; idx < moList.size(); idx++) {
            int qi = moList[idx];
            int l = qs[qi].l, r = qs[qi].r, op = qs[qi].op, x = qs[qi].x;
            while (L > l) add(a[--L]);
            while (R < r) add(a[++R]);
            while (L < l) del(a[L++]);
            while (R > r) del(a[R--]);
            bool ok = false;
            if (op == 1) {
                ok = (now & (now << x)).any();
            } else if (op == 2) {
                ok = (now & (rnow >> (MAXV - x))).any();
            } else if (op == 3) {
                if (x == 0) ok = now[0];
                else if (x <= MAXV) {
                    const vector<pair<int, int> >& vp = divPairs[x];
                    for (size_t j = 0; j < vp.size(); j++) {
                        if (now[vp[j].first] && now[vp[j].second]) { ok = true; break; }
                    }
                }
            } else { // op == 4, x >= B
                for (int v = 1; v * x <= MAXV; v++) {
                    if (now[v] && now[v * x]) { ok = true; break; }
                }
            }
            ans[qi] = ok ? 1 : 0;
        }
    }
    string out; out.reserve((size_t)m * 5);
    for (int i = 0; i < m; i++) out += ans[i] ? "yuno\n" : "yumi\n";
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
