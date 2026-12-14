#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<int> a;
vector<char> sym;
vector<int> vals;
int M;

struct BIT {
    vector<int> tval;
    vector<int> tidx;
    int n;
    void init(int n_) {
        n = n_;
        tval.assign(n + 2, -1);
        tidx.assign(n + 2, -1);
    }
    void upd(int p, int v, int idx) {
        for (; p <= n; p += p & -p)
            if (v > tval[p]) { tval[p] = v; tidx[p] = idx; }
    }
    pair<int,int> qry(int p) {
        int v = -1, idx = -1;
        for (; p > 0; p -= p & -p)
            if (tval[p] > v) { v = tval[p]; idx = tidx[p]; }
        return {v, idx};
    }
};

int main() {
    scanf("%d %d", &n, &k);
    a.resize(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    sym.resize(k);
    for (int j = 0; j < k; j++) {
        char buf[4]; scanf("%s", buf); sym[j] = buf[0];
    }
    vals = a;
    sort(vals.begin() + 1, vals.end());
    vals.erase(unique(vals.begin() + 1, vals.end()), vals.end());
    M = (int)vals.size() - 1;
    vector<int> pos(n + 1);
    for (int i = 1; i <= n; i++)
        pos[i] = lower_bound(vals.begin() + 1, vals.end(), a[i]) - vals.begin();

    vector<vector<int>> dp(k, vector<int>(n + 1, -1));
    vector<vector<int>> par(k, vector<int>(n + 1, -1));

    vector<BIT> bitL(k), bitR(k);
    vector<vector<int>> eqVal(k, vector<int>(M + 2, -1));
    vector<vector<int>> eqIdx(k, vector<int>(M + 2, -1));
    for (int j = 0; j < k; j++) {
        if (sym[j] == '<') bitL[j].init(M);
        else if (sym[j] == '>') bitR[j].init(M);
    }

    auto query = [&](int state, int p) -> pair<int,int> {
        if (sym[state] == '<') return bitL[state].qry(p - 1);
        if (sym[state] == '>') return bitR[state].qry(M - p + 1);
        return {eqVal[state][p], eqIdx[state][p]};
    };
    auto insert = [&](int state, int p, int val, int idx) {
        if (sym[state] == '<') bitL[state].upd(p, val, idx);
        else if (sym[state] == '>') bitR[state].upd(M - p + 1, val, idx);
        else if (val > eqVal[state][p]) { eqVal[state][p] = val; eqIdx[state][p] = idx; }
    };

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < k; j++) {
            int prevj = (j - 1 + k) % k;
            pair<int,int> q = query(prevj, pos[i]);
            if (q.first >= 0) {
                dp[j][i] = q.first + 1;
                par[j][i] = q.second;
            }
        }
        if (dp[0][i] < 1) dp[0][i] = 1;
        for (int j = 0; j < k; j++)
            if (dp[j][i] >= 0) insert(j, pos[i], dp[j][i], i);
    }

    int best = 0, bestJ = 0, bestI = 1;
    for (int j = 0; j < k; j++)
        for (int i = 1; i <= n; i++)
            if (dp[j][i] > best) { best = dp[j][i]; bestJ = j; bestI = i; }

    vector<int> ans;
    int cur = bestI, curJ = bestJ;
    while (true) {
        ans.push_back(a[cur]);
        if (dp[curJ][cur] == 1) break;
        int p = par[curJ][cur];
        if (p < 0) break;
        curJ = (curJ - 1 + k) % k;
        cur = p;
    }
    reverse(ans.begin(), ans.end());
    printf("%d\n", best);
    for (int i = 0; i < (int)ans.size(); i++)
        printf("%d%c", ans[i], i + 1 == (int)ans.size() ? '\n' : ' ');
    return 0;
}
// Time: O(n k log n), Memory: O(n k)
