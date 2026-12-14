#include <bits/stdc++.h>
using namespace std;

int N;
vector<vector<int> > adj;
vector<int> dl;          // distance to nearest leaf
vector<char> removed;
vector<int> par_, sz_;
vector<long long> ans;

static void bfsLeaves() {
    dl.assign(N, -1);
    vector<int> q;
    q.reserve(N);
    for (int i = 0; i < N; i++) if ((int)adj[i].size() <= 1) { dl[i] = 0; q.push_back(i); }
    for (size_t h = 0; h < q.size(); h++) {
        int u = q[h];
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (dl[v] < 0) { dl[v] = dl[u] + 1; q.push_back(v); }
        }
    }
}

vector<int> order_;

static void collect(int start) {
    order_.clear();
    order_.push_back(start);
    par_[start] = -1;
    for (size_t i = 0; i < order_.size(); i++) {
        int u = order_[i];
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (v == par_[u] || removed[v]) continue;
            par_[v] = u;
            order_.push_back(v);
        }
    }
}

static int findCentroid() {
    int total = (int)order_.size();
    for (int i = total - 1; i >= 0; i--) {
        int u = order_[i];
        sz_[u] = 1;
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (v == par_[u] || removed[v]) continue;
            sz_[u] += sz_[v];
        }
    }
    int best = -1, bestVal = INT_MAX;
    for (int i = 0; i < total; i++) {
        int u = order_[i];
        int mx = total - sz_[u];
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (v == par_[u] || removed[v]) continue;
            if (sz_[v] > mx) mx = sz_[v];
        }
        if (mx < bestVal) { bestVal = mx; best = u; }
    }
    return best;
}

// sorted keys + prefix sums of weights
static void buildTable(vector<pair<int, long long> > &v, vector<int> &keys, vector<long long> &pref) {
    sort(v.begin(), v.end());
    int m = (int)v.size();
    keys.resize(m);
    pref.assign(m + 1, 0);
    for (int i = 0; i < m; i++) { keys[i] = v[i].first; pref[i + 1] = pref[i] + v[i].second; }
}

static long long query(const vector<int> &keys, const vector<long long> &pref, int t) {
    // sum of weights with key <= t
    int pos = (int)(upper_bound(keys.begin(), keys.end(), t) - keys.begin());
    return pref[pos];
}

static void process(int c) {
    // members: (node, depth)
    static vector<pair<int, int> > mem;
    mem.clear();
    mem.push_back(make_pair(c, 0));
    vector<pair<int, long long> > allv;
    allv.push_back(make_pair(dl[c], 2 - (long long)adj[c].size()));
    // per subtree collect
    vector<vector<pair<int, long long> > > subs;
    vector<vector<pair<int, int> > > submem;
    for (size_t k = 0; k < adj[c].size(); k++) {
        int v = adj[c][k];
        if (removed[v]) continue;
        vector<pair<int, long long> > cur;
        vector<pair<int, int> > cm;
        vector<pair<int, int> > stk;   // (node, depth)
        stk.push_back(make_pair(v, 1));
        int pr = c;
        // iterative DFS using explicit stack with parent tracking
        vector<int> nodes, pars, deps;
        nodes.push_back(v); pars.push_back(c); deps.push_back(1);
        for (size_t i = 0; i < nodes.size(); i++) {
            int u = nodes[i], p = pars[i], dp = deps[i];
            cur.push_back(make_pair(dl[u] - dp, 2 - (long long)adj[u].size()));
            cm.push_back(make_pair(u, dp));
            allv.push_back(make_pair(dl[u] - dp, 2 - (long long)adj[u].size()));
            for (size_t j = 0; j < adj[u].size(); j++) {
                int w = adj[u][j];
                if (w == p || removed[w]) continue;
                nodes.push_back(w); pars.push_back(u); deps.push_back(dp + 1);
            }
        }
        subs.push_back(cur);
        submem.push_back(cm);
    }
    vector<int> akeys; vector<long long> apref;
    buildTable(allv, akeys, apref);
    for (size_t s = 0; s < subs.size(); s++) {
        vector<int> skeys; vector<long long> spref;
        buildTable(subs[s], skeys, spref);
        for (size_t i = 0; i < submem[s].size(); i++) {
            int u = submem[s][i].first, dp = submem[s][i].second;
            ans[u] -= query(skeys, spref, dp);
        }
        for (size_t i = 0; i < submem[s].size(); i++) mem.push_back(submem[s][i]);
    }
    for (size_t i = 0; i < mem.size(); i++) {
        int u = mem[i].first, dp = mem[i].second;
        ans[u] += query(akeys, apref, dp);
    }
}

static void decompose(int start) {
    collect(start);
    int c = findCentroid();
    process(c);
    removed[c] = 1;
    for (size_t k = 0; k < adj[c].size(); k++) {
        int v = adj[c][k];
        if (!removed[v]) decompose(v);
    }
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    adj.assign(N, vector<int>());
    vector<pair<int, int> > es;
    es.reserve(N);
    for (int i = 0; i + 1 < N; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        a--; b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
        es.push_back(make_pair(a, b));
    }
    bfsLeaves();
    removed.assign(N, 0);
    par_.assign(N, -1);
    sz_.assign(N, 0);
    ans.assign(N, 0);
    decompose(0);
    for (int i = 0; i < N; i++) {
        long long r = ((int)adj[i].size() == 1) ? 1 : ans[i];
        printf("%lld\n", r);
    }
    return 0;
}
