#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXN = 400005;
const int LOG = 20;

// SAM on reversed string
int samLen[MAXN], fa[LOG][MAXN];
int ch[26][MAXN];
int id[MAXN];
int cnt, last;

int Fir[MAXN], To[MAXN], Nxt[MAXN];
int lst[MAXN];

struct Sub {
    int l, r, pos, ID;
    char type;
};
Sub sub[MAXN];
int start[MAXN], End[MAXN];

struct Graph {
    int n;
    vector<vector<int>> g;
    vector<int> indeg, val;
    vector<ll> dp;
    void init(int n_) {
        n = n_;
        g.assign(n, {});
        indeg.assign(n, 0);
        val.assign(n, 0);
    }
    void add(int a, int b) {
        g[a].push_back(b);
        indeg[b]++;
    }
    ll solve() {
        dp.assign(n, 0);
        queue<int> q;
        int processed = 0;
        for (int i = 0; i < n; ++i) {
            dp[i] = val[i];
            if (indeg[i] == 0) q.push(i);
        }
        while (!q.empty()) {
            int p = q.front(); q.pop();
            processed++;
            for (int pp : g[p]) {
                dp[pp] = max(dp[pp], dp[p] + val[pp]);
                if (--indeg[pp] == 0) q.push(pp);
            }
        }
        if (processed != n) return -1;
        ll res = 0;
        for (int i = 0; i < n; ++i) res = max(res, dp[i]);
        return res;
    }
};

Graph graph;

void clearSAM() {
    for (int i = 1; i <= cnt; ++i) {
        for (int j = 0; j < 26; ++j) ch[j][i] = 0;
        Fir[i] = lst[i] = 0;
    }
    fa[0][1] = 0;
    samLen[1] = 0;
    samLen[0] = -1e9;
    cnt = last = 1;
}

int findState(int p, int Len) {
    for (int i = LOG - 1; i >= 0; --i)
        if (fa[i][p] != 0 && samLen[fa[i][p]] >= Len)
            p = fa[i][p];
    return p;
}

void insertSAM(int c) {
    int p = last, cur = last = ++cnt;
    samLen[cur] = samLen[p] + 1;
    while (p != 0 && ch[c][p] == 0) {
        ch[c][p] = cur;
        p = fa[0][p];
    }
    if (p == 0) fa[0][cur] = 1;
    else {
        int d = ch[c][p];
        if (samLen[d] == samLen[p] + 1) fa[0][cur] = d;
        else {
            int clone = ++cnt;
            samLen[clone] = samLen[p] + 1;
            fa[0][clone] = fa[0][d];
            for (int i = 0; i < 26; ++i) ch[i][clone] = ch[i][d];
            while (p != 0 && ch[c][p] == d) {
                ch[c][p] = clone;
                p = fa[0][p];
            }
            fa[0][d] = fa[0][cur] = clone;
        }
    }
}

void buildParentTree() {
    for (int i = 2; i <= cnt; ++i) {
        To[i] = i;
        Nxt[i] = Fir[fa[0][i]];
        Fir[fa[0][i]] = i;
    }
}

bool comp(const Sub &a, const Sub &b) {
    if (a.pos != b.pos) return a.pos < b.pos;
    int la = a.r - a.l, lb = b.r - b.l;
    if (la == lb) return a.type == 'b';
    return la < lb;
}

void dfs(int x) {
    if (start[x] < End[x]) {
        if (lst[fa[0][x]] != 0)
            graph.add(lst[fa[0][x]], sub[start[x]].ID);
        if (sub[start[x]].type == 'b')
            lst[x] = sub[start[x]].ID;
        for (int j = start[x] + 1; j < End[x]; ++j) {
            if (lst[x] != 0)
                graph.add(lst[x], sub[j].ID);
            if (sub[j].type == 'b')
                lst[x] = sub[j].ID;
        }
    }
    for (int j = Fir[x]; j != 0; j = Nxt[j]) {
        lst[To[j]] = lst[x];
        dfs(To[j]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        string S;
        cin >> S;
        int n = (int)S.size();
        clearSAM();
        for (int i = n - 1; i >= 0; --i) {
            insertSAM(S[i] - 'a');
            id[i] = last;
        }
        for (int k = 1; k < LOG; ++k) {
            fa[k][0] = 0;
            for (int j = 1; j <= cnt; ++j)
                fa[k][j] = fa[k-1][fa[k-1][j]];
        }
        int na;
        cin >> na;
        for (int i = 0; i < na; ++i) {
            cin >> sub[i].l >> sub[i].r;
            int len = sub[i].r - sub[i].l + 1;
            sub[i].pos = findState(id[sub[i].l - 1], len);
            sub[i].type = 'a';
            sub[i].ID = i;
        }
        int nb;
        cin >> nb;
        for (int i = na; i < na + nb; ++i) {
            cin >> sub[i].l >> sub[i].r;
            int len = sub[i].r - sub[i].l + 1;
            sub[i].pos = findState(id[sub[i].l - 1], len);
            sub[i].type = 'b';
            sub[i].ID = i;
        }
        int tot = na + nb;
        graph.init(tot);
        for (int i = 0; i < na; ++i) graph.val[i] = sub[i].r - sub[i].l + 1;
        buildParentTree();
        sort(sub, sub + tot, comp);
        End[cnt] = tot;
        int p = 0;
        for (int i = 1; i <= cnt; ++i) {
            while (p < tot && sub[p].pos == i) p++;
            start[i + 1] = End[i] = p;
        }
        dfs(1);
        int m;
        cin >> m;
        for (int i = 0; i < m; ++i) {
            int x, y;
            cin >> x >> y;
            graph.add(x - 1, na + y - 1);
        }
        cout << graph.solve() << '\n';
    }
    return 0;
}
