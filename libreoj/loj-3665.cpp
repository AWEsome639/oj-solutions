#include <bits/stdc++.h>
using namespace std;

int N, K, M, Q;
vector<int> Rr, Ll;

struct Seg {
    int n;
    vector<int> mx, mn;
    Seg(const vector<int>& a) {
        n = (int)a.size() - 1;
        mx.assign(4 * n + 4, 0);
        mn.assign(4 * n + 4, 0);
        build(1, 1, n, a);
    }
    void build(int o, int l, int r, const vector<int>& a) {
        if (l == r) { mx[o] = mn[o] = a[l]; return; }
        int mid = (l + r) / 2;
        build(o * 2, l, mid, a);
        build(o * 2 + 1, mid + 1, r, a);
        mx[o] = max(mx[o * 2], mx[o * 2 + 1]);
        mn[o] = min(mn[o * 2], mn[o * 2 + 1]);
    }
    int qmax(int o, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return mx[o];
        int mid = (l + r) / 2, res = 0;
        if (ql <= mid) res = max(res, qmax(o * 2, l, mid, ql, qr));
        if (qr > mid) res = max(res, qmax(o * 2 + 1, mid + 1, r, ql, qr));
        return res;
    }
    int qmin(int o, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return mn[o];
        int mid = (l + r) / 2, res = N + 1;
        if (ql <= mid) res = min(res, qmin(o * 2, l, mid, ql, qr));
        if (qr > mid) res = min(res, qmin(o * 2 + 1, mid + 1, r, ql, qr));
        return res;
    }
    int maxR(int l, int r) { return qmax(1, 1, n, l, r); }
    int minL(int l, int r) { return qmin(1, 1, n, l, r); }
};

int main() {
    scanf("%d%d", &N, &K);
    scanf("%d", &M);
    Rr.assign(N + 1, 0);
    Ll.assign(N + 1, 0);
    vector<vector<int>> addR(N + 2), delR(N + 2);
    vector<vector<int>> addL(N + 2), delL(N + 2);
    for (int i = 0; i < M; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        if (a < b) {
            addR[a].push_back(b);
            delR[min(a + K, N + 1)].push_back(b);
        } else {
            int lo = max(a - K + 1, b + 1);
            addL[lo].push_back(b);
            delL[a + 1].push_back(b);
        }
    }
    multiset<int> ms;
    for (int x = 1; x <= N; x++) {
        for (int b : addR[x]) ms.insert(b);
        for (int b : delR[x]) ms.erase(ms.find(b));
        int best = ms.empty() ? x : *ms.rbegin();
        Rr[x] = max(x, best);
    }
    ms.clear();
    for (int x = 1; x <= N; x++) {
        for (int b : addL[x]) ms.insert(b);
        for (int b : delL[x]) ms.erase(ms.find(b));
        int best = ms.empty() ? x : *ms.begin();
        Ll[x] = min(x, best);
    }

    int LOG = 1;
    while ((1 << LOG) <= N) LOG++;
    vector<vector<int>> upR(LOG, vector<int>(N + 1));
    vector<vector<int>> upL(LOG, vector<int>(N + 1));
    vector<Seg*> segR, segL;
    for (int x = 1; x <= N; x++) {
        upR[0][x] = Rr[x];
        upL[0][x] = Ll[x];
    }
    segR.push_back(new Seg(upR[0]));
    segL.push_back(new Seg(upL[0]));
    for (int k = 1; k < LOG; k++) {
        for (int x = 1; x <= N; x++) {
            int l = upL[k - 1][x], r = upR[k - 1][x];
            upR[k][x] = segR[k - 1]->maxR(l, r);
            upL[k][x] = segL[k - 1]->minL(l, r);
        }
        segR.push_back(new Seg(upR[k]));
        segL.push_back(new Seg(upL[k]));
    }

    scanf("%d", &Q);
    while (Q--) {
        int s, t;
        scanf("%d%d", &s, &t);
        if (s == t) { printf("0\n"); continue; }
        int l = s, r = s, ans = 0;
        if (t > s) {
            for (int k = LOG - 1; k >= 0; k--) {
                int rc = segR[k]->maxR(l, r);
                if (rc < t) {
                    int lc = segL[k]->minL(l, r);
                    l = lc; r = rc;
                    ans += 1 << k;
                }
            }
            if (segR[0]->maxR(l, r) >= t) ans++;
            else { printf("-1\n"); continue; }
        } else {
            for (int k = LOG - 1; k >= 0; k--) {
                int lc = segL[k]->minL(l, r);
                if (lc > t) {
                    int rc = segR[k]->maxR(l, r);
                    l = lc; r = rc;
                    ans += 1 << k;
                }
            }
            if (segL[0]->minL(l, r) <= t) ans++;
            else { printf("-1\n"); continue; }
        }
        printf("%d\n", ans);
    }
    return 0;
}
// Time: O((N+M) log N + Q log N), Memory: O(N log N)
