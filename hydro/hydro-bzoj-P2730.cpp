// BZOJ 2730 / HNOI2012 Mine Construction (kuangchang dajian)
// Vertex-biconnected components + block-cut tree, iterative Tarjan.
// C++14, scanf based, pure ASCII.
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int m;
    int cas = 0;
    while (scanf("%d", &m) == 1 && m > 0) {
        ++cas;
        vector<int> A(m), B(m);
        vector<int> lab;
        lab.reserve(2 * m);
        for (int i = 0; i < m; ++i) {
            int s, t;
            scanf("%d%d", &s, &t);
            A[i] = s;
            B[i] = t;
            lab.push_back(s);
            lab.push_back(t);
        }
        sort(lab.begin(), lab.end());
        lab.erase(unique(lab.begin(), lab.end()), lab.end());
        int n = (int)lab.size();

        vector<pair<int, int> > pr;
        pr.reserve(m);
        for (int i = 0; i < m; ++i) {
            int a = (int)(lower_bound(lab.begin(), lab.end(), A[i]) - lab.begin());
            int b = (int)(lower_bound(lab.begin(), lab.end(), B[i]) - lab.begin());
            if (a == b) continue;
            if (a > b) swap(a, b);
            pr.push_back(make_pair(a, b));
        }
        sort(pr.begin(), pr.end());
        pr.erase(unique(pr.begin(), pr.end()), pr.end());

        int ec = (int)pr.size();
        vector<int> eu(ec), ev(ec);
        vector<vector<pair<int, int> > > adj(n);
        for (int i = 0; i < ec; ++i) {
            eu[i] = pr[i].first;
            ev[i] = pr[i].second;
            adj[eu[i]].push_back(make_pair(ev[i], i));
            adj[ev[i]].push_back(make_pair(eu[i], i));
        }

        vector<int> dfn(n, 0), low(n, 0), pe(n, -1), ch(n, 0);
        vector<char> isCut(n, 0);
        vector<int> est;
        vector<vector<int> > blocks;
        int timer = 0;
        int iso = 0;

        for (int root = 0; root < n; ++root) {
            if (dfn[root]) continue;
            if (adj[root].empty()) {
                ++iso;
                continue;
            }
            dfn[root] = low[root] = ++timer;
            vector<pair<int, int> > st;
            st.push_back(make_pair(root, 0));
            while (!st.empty()) {
                int u = st.back().first;
                int idx = st.back().second;
                if (idx < (int)adj[u].size()) {
                    int v = adj[u][idx].first;
                    int eid = adj[u][idx].second;
                    st.back().second = idx + 1;
                    if (eid == pe[u]) continue;
                    if (!dfn[v]) {
                        pe[v] = eid;
                        ++ch[u];
                        dfn[v] = low[v] = ++timer;
                        est.push_back(eid);
                        st.push_back(make_pair(v, 0));
                    } else if (dfn[v] < dfn[u]) {
                        est.push_back(eid);
                        if (dfn[v] < low[u]) low[u] = dfn[v];
                    }
                } else {
                    st.pop_back();
                    int p = pe[u];
                    if (p != -1) {
                        int par = (eu[p] == u) ? ev[p] : eu[p];
                        if (low[u] < low[par]) low[par] = low[u];
                        if (low[u] >= dfn[par]) {
                            vector<int> vs;
                            while (true) {
                                int e2 = est.back();
                                est.pop_back();
                                vs.push_back(eu[e2]);
                                vs.push_back(ev[e2]);
                                if (e2 == p) break;
                            }
                            sort(vs.begin(), vs.end());
                            vs.erase(unique(vs.begin(), vs.end()), vs.end());
                            blocks.push_back(vs);
                            if (pe[par] != -1) isCut[par] = 1;
                        }
                    }
                }
            }
            if (ch[root] > 1) isCut[root] = 1;
        }

        long long ans = iso;
        unsigned long long ways = 1;
        for (size_t bi = 0; bi < blocks.size(); ++bi) {
            const vector<int>& vs = blocks[bi];
            int sz = (int)vs.size();
            int cuts = 0;
            for (int j = 0; j < sz; ++j) {
                if (isCut[vs[j]]) ++cuts;
            }
            if (cuts == 0) {
                ans += 2;
                ways *= (unsigned long long)sz * (unsigned long long)(sz - 1) / 2ULL;
            } else if (cuts == 1) {
                ans += 1;
                ways *= (unsigned long long)(sz - 1);
            }
        }
        printf("Case %d: %lld %llu\n", cas, ans, ways);
    }
    return 0;
}
