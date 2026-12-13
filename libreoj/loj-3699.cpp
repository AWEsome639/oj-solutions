#include <bits/stdc++.h>
using namespace std;
int N;
struct Seg {
    vector<int> t;
    Seg(int n) { t.assign(4 * n + 5, 0); }
    void upd(int node, int l, int r, int pos, int v) {
        if (l == r) { t[node] = max(t[node], v); return; }
        int mid = (l + r) / 2;
        if (pos <= mid) upd(node * 2, l, mid, pos, v);
        else upd(node * 2 + 1, mid + 1, r, pos, v);
        t[node] = max(t[node * 2], t[node * 2 + 1]);
    }
    int qry(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return t[node];
        int mid = (l + r) / 2;
        return max(qry(node * 2, l, mid, ql, qr),
                  qry(node * 2 + 1, mid + 1, r, ql, qr));
    }
    void upd(int pos, int v) { upd(1, 1, N, pos, v); }
    int qry(int l, int r) {
        if (l > r) return 0;
        return qry(1, 1, N, l, r);
    }
};
int main() {
    scanf("%d", &N);
    vector<int> p(N);
    for (int i = 0; i < N; i++) scanf("%d", &p[i]);
    string s;
    cin >> s;
    Seg segU(N), segD(N);
    int best = 1;
    for (int i = 0; i < N; i++) {
        int x = p[i];
        vector<int> cands;
        cands.push_back(1);
        int ku = segU.qry(1, x - 1);
        if (ku >= 1) cands.push_back(ku + 1);
        int kd = segD.qry(x + 1, N);
        if (kd >= 1) cands.push_back(kd + 1);
        for (int k : cands) {
            best = max(best, k);
            if (k >= N) continue;
            char nxt = s[k - 1];
            if (nxt == 'U') segU.upd(x, k);
            else segD.upd(x, k);
        }
    }
    printf("%d\n", best - 1);
    return 0;
}
// Time: O(N log N), Memory: O(N)
