#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<int> val, idx;
    BIT(int n): n(n), val(n + 1, 0), idx(n + 1, 0) {}
    void upd(int p, int v, int id) {
        for (; p <= n; p += p & -p) {
            if (v > val[p]) { val[p] = v; idx[p] = id; }
        }
    }
    pair<int,int> qry(int p) {
        int v = 0, id = 0;
        for (; p > 0; p -= p & -p) {
            if (val[p] > v) { v = val[p]; id = idx[p]; }
        }
        return make_pair(v, id);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    vector<int> vals;
    for (int i = 1; i <= n; ++i) { cin >> a[i]; vals.push_back(a[i]); }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int V = vals.size();
    auto pos = [&](int x) {
        return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
    };
    vector<char> sym(k);
    for (int i = 0; i < k; ++i) {
        string t; cin >> t; sym[i] = t[0];
    }
    BIT bitL(V), bitG(V);
    vector<int> exVal(V + 1, 0), exIdx(V + 1, 0);
    vector<int> f(n + 1, 0), par(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int p = pos(a[i]);
        pair<int,int> lv = bitL.qry(p - 1);
        pair<int,int> gv = bitG.qry(V - p);
        int ev = exVal[p], eid = exIdx[p];
        int best = 0, who = 0, pid = 0;
        if (lv.first > best) { best = lv.first; who = 1; pid = lv.second; }
        if (gv.first > best) { best = gv.first; who = 2; pid = gv.second; }
        if (ev > best) { best = ev; who = 3; pid = eid; }
        f[i] = best + 1;
        par[i] = pid;
        char s = sym[(f[i] - 1) % k];
        if (s == '<') bitL.upd(p, f[i], i);
        else if (s == '>') bitG.upd(V - p + 1, f[i], i);
        else {
            if (f[i] > exVal[p]) { exVal[p] = f[i]; exIdx[p] = i; }
        }
    }
    int bestEnd = 1;
    for (int i = 2; i <= n; ++i) if (f[i] > f[bestEnd]) bestEnd = i;
    cout << f[bestEnd] << '\n';
    vector<int> seq;
    int cur = bestEnd;
    while (cur) { seq.push_back(a[cur]); cur = par[cur]; }
    reverse(seq.begin(), seq.end());
    for (size_t i = 0; i < seq.size(); ++i) {
        if (i) cout << ' ';
        cout << seq[i];
    }
    cout << '\n';
    return 0;
}
// Time: O(n log n), Memory: O(n)
