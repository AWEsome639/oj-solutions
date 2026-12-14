#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<pair<int,int>> edges(m);
    unordered_set<long long> exists;
    exists.reserve(m * 2 + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        edges[i] = {a, b};
        exists.insert((long long)a * (n + 1) + b);
    }

    int t;
    scanf("%d", &t);

    unordered_set<long long> req;
    unordered_map<long long, long long> succ, pred;
    bool ok = true;

    for (int s = 0; s < t; ++s) {
        int k;
        scanf("%d", &k);
        vector<int> seq(k);
        for (int j = 0; j < k; ++j) scanf("%d", &seq[j]);
        for (int j = 0; j + 1 < k; ++j) {
            long long e = (long long)seq[j] * (n + 1) + seq[j + 1];
            if (!exists.count(e)) ok = false;
            req.insert(e);
            if (j + 1 < k - 1) {
                long long nxt = (long long)seq[j + 1] * (n + 1) + seq[j + 2];
                if (succ.count(e) && succ[e] != nxt) ok = false;
                succ[e] = nxt;
                if (pred.count(nxt) && pred[nxt] != e) ok = false;
                pred[nxt] = e;
            }
        }
    }

    vector<int> indeg(n + 1, 0), outdeg(n + 1, 0);
    for (auto &e : edges) {
        outdeg[e.first]++;
        indeg[e.second]++;
    }
    for (int i = 1; i <= n; ++i)
        if (indeg[i] != outdeg[i]) ok = false;

    if (!ok) { printf("NIE\n"); return 0; }

    vector<vector<int>> freeAdj(n + 1);
    for (auto &e : edges) {
        long long key = (long long)e.first * (n + 1) + e.second;
        if (!req.count(key)) freeAdj[e.first].push_back(e.second);
    }

    vector<vector<vector<int>>> startChains(n + 1);
    unordered_set<long long> seen;

    for (long long e : req) {
        if (seen.count(e)) continue;
        long long cur = e;
        while (pred.count(cur) && !seen.count(pred[cur])) cur = pred[cur];
        vector<int> ch;
        long long x = cur;
        while (true) {
            int u = x / (n + 1), v = x % (n + 1);
            if (ch.empty()) ch.push_back(u);
            ch.push_back(v);
            seen.insert(x);
            if (!succ.count(x)) break;
            x = succ[x];
            if (x == cur) break;
        }
        startChains[ch[0]].push_back(ch);
    }

    if ((int)seen.size() != (int)req.size()) { printf("NIE\n"); return 0; }

    vector<int> tour;
    stack<int> st;
    st.push(1);
    while (!st.empty()) {
        int u = st.top();
        if (!startChains[u].empty()) {
            vector<int> ch = startChains[u].back();
            startChains[u].pop_back();
            for (int i = 1; i < (int)ch.size(); ++i) st.push(ch[i]);
        } else if (!freeAdj[u].empty()) {
            int v = freeAdj[u].back();
            freeAdj[u].pop_back();
            st.push(v);
        } else {
            st.pop();
            tour.push_back(u);
        }
    }

    reverse(tour.begin(), tour.end());
    if ((int)tour.size() != m + 1) { printf("NIE\n"); return 0; }

    printf("TAK\n");
    for (int v : tour) printf("%d\n", v);
    return 0;
}
// Time: O(n + m + total sequence length), Memory: O(n + m + total sequence length)
