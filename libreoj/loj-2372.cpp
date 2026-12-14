#include <bits/stdc++.h>
using namespace std;

static int R, C;
static vector<int> blk;
static int occJ, occJ1, b0, b1, b2;
static vector<pair<int,int> > trans;

static void dfs(int i, int usedJ, int used1, int used2, int cnt) {
    if (i >= R) { trans.push_back(make_pair((occJ1 | used1) | ((used2) << R), cnt)); return; }
    int cJ = occJ | b0, c1 = occJ1 | b1;
    if (((cJ >> i) & 1) || ((usedJ >> i) & 1)) { dfs(i + 1, usedJ, used1, used2, cnt); return; }
    // leave this cell empty
    dfs(i + 1, usedJ, used1, used2, cnt);
    // 2 rows x 3 cols (rows i,i+1 ; cols j,j+1,j+2)
    if (i + 1 < R) {
        bool ok = true;
        if (((cJ >> (i + 1)) & 1) || ((usedJ >> (i + 1)) & 1)) ok = false;
        if (ok && (((c1 >> i) & 1) || ((c1 >> (i + 1)) & 1) || ((used1 >> i) & 1) || ((used1 >> (i + 1)) & 1))) ok = false;
        if (ok && (((b2 >> i) & 1) || ((b2 >> (i + 1)) & 1) || ((used2 >> i) & 1) || ((used2 >> (i + 1)) & 1))) ok = false;
        if (ok) dfs(i + 1, usedJ | (3 << i), used1 | (3 << i), used2 | (3 << i), cnt + 1);
    }
    // 3 rows x 2 cols (rows i,i+1,i+2 ; cols j,j+1)
    if (i + 2 < R) {
        bool ok = true;
        for (int d = 0; d <= 2; d++) {
            if (((cJ >> (i + d)) & 1) || ((usedJ >> (i + d)) & 1)) ok = false;
            if (((c1 >> (i + d)) & 1) || ((used1 >> (i + d)) & 1)) ok = false;
        }
        if (ok) dfs(i + 1, usedJ | (7 << i), used1 | (7 << i), used2, cnt + 1);
    }
}

static int solveCase(int n, int m, vector<pair<int,int> > &bad) {
    // bad: (row, col) 0-indexed in n x m; choose orientation so that rows = min(n,m) <= 10
    vector<vector<char> > grid;
    if (m <= n) { R = m; C = n; grid.assign(R, vector<char>(C, 0)); for (size_t i = 0; i < bad.size(); i++) grid[bad[i].second][bad[i].first] = 1; }
    else { R = n; C = m; grid.assign(R, vector<char>(C, 0)); for (size_t i = 0; i < bad.size(); i++) grid[bad[i].first][bad[i].second] = 1; }
    blk.assign(C + 2, (1 << R) - 1);
    for (int j = 0; j < C; j++) { int mask = 0; for (int i = 0; i < R; i++) if (grid[i][j]) mask |= (1 << i); blk[j] = mask; }
    unordered_map<int,int> dp, ndp;
    dp.max_load_factor(0.7f);
    dp.reserve(1024);
    dp[0] = 0;
    for (int j = 0; j < C; j++) {
        ndp.clear();
        b0 = blk[j]; b1 = blk[j + 1]; b2 = blk[j + 2];
        for (unordered_map<int,int>::iterator it = dp.begin(); it != dp.end(); ++it) {
            int st = it->first; int val = it->second;
            occJ = st & ((1 << R) - 1); occJ1 = st >> R;
            trans.clear();
            dfs(0, 0, 0, 0, 0);
            for (size_t t = 0; t < trans.size(); t++) {
                int ns = trans[t].first, cnt = trans[t].second;
                int nv = val + cnt;
                unordered_map<int,int>::iterator f = ndp.find(ns);
                if (f == ndp.end()) ndp.insert(make_pair(ns, nv));
                else if (f->second < nv) f->second = nv;
            }
        }
        dp.swap(ndp);
    }
    int best = 0;
    for (unordered_map<int,int>::iterator it = dp.begin(); it != dp.end(); ++it) if (it->second > best) best = it->second;
    return best;
}

int main() {
    int D;
    if (scanf("%d", &D) != 1) return 0;
    for (int tc = 0; tc < D; tc++) {
        int n, m, k;
        if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
        vector<pair<int,int> > bad;
        bad.reserve(k);
        for (int i = 0; i < k; i++) { int x, y; if (scanf("%d %d", &x, &y) != 2) return 0; bad.push_back(make_pair(x - 1, y - 1)); }
        printf("%d\n", solveCase(n, m, bad));
    }
    return 0;
}
