#include <bits/stdc++.h>
using namespace std;
// eJOI 2018 Cycle Sort
// Misplaced positions form directed edges a_i -> b_i (labels i).
// Each weak component has an Euler circuit; reversed label order is one valid rotation.
// Merging t components: concatenate their cycles into one rotation + rotate their first
// positions (second rotation), costing extra t indices and replacing t ops by 2.
int main() {
    int n, s;
    if (scanf("%d %d", &n, &s) != 2) return 0;
    vector<long long> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
    for (int i = 1; i <= n; ++i) b[i] = a[i];
    sort(b.begin() + 1, b.end());
    vector<long long> vals(b.begin() + 1, b.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int V = (int)vals.size();
    vector<int> head(V + 1, 0), to(1, 0), nxt(1, 0), lab(1, 0);
    int ec = 0, k = 0;
    for (int i = 1; i <= n; ++i) {
        int u = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
        int v = (int)(lower_bound(vals.begin(), vals.end(), b[i]) - vals.begin()) + 1;
        if (u == v) continue;
        ++k;
        to.push_back(v); lab.push_back(i); nxt.push_back(head[u]); head[u] = (int)to.size() - 1;
        ec++;
    }
    if (k > s) { puts("-1"); return 0; }
    vector<char> used(ec + 1, 0);
    vector<int> ptr(V + 1);
    for (int v = 1; v <= V; ++v) ptr[v] = head[v];
    vector<vector<int>> comps;
    vector<int> stV, stE;
    for (int start = 1; start <= V; ++start) {
        if (!head[start]) continue;
        // any unused edge out of start?
        int e = ptr[start];
        while (e && used[e]) e = nxt[e];
        ptr[start] = e;
        if (!e) continue;
        vector<int> ans;
        stV.clear(); stE.clear();
        stV.push_back(start);
        while (!stV.empty()) {
            int u = stV.back();
            int &pe = ptr[u];
            while (pe && used[pe]) pe = nxt[pe];
            if (pe) {
                int id = pe;
                used[id] = 1;
                pe = nxt[id];
                stV.push_back(to[id]);
                stE.push_back(lab[id]);
            } else {
                stV.pop_back();
                if (!stE.empty()) { ans.push_back(stE.back()); stE.pop_back(); }
            }
        }
        comps.push_back(ans);
    }
    int cnt = (int)comps.size();
    if (cnt <= 1 || s - k <= 1) {
        printf("%d\n", cnt);
        for (int i = 0; i < cnt; ++i) {
            printf("%d\n", (int)comps[i].size());
            for (size_t j = 0; j < comps[i].size(); ++j) printf("%d%c", comps[i][j], j + 1 == comps[i].size() ? '\n' : ' ');
        }
        return 0;
    }
    int t = min(s - k, cnt);
    printf("%d\n", cnt - t + 2);
    for (int i = t; i < cnt; ++i) {
        printf("%d\n", (int)comps[i].size());
        for (size_t j = 0; j < comps[i].size(); ++j) printf("%d%c", comps[i][j], j + 1 == comps[i].size() ? '\n' : ' ');
    }
    // merged big rotation: concatenate cycles of comps[0..t-1]
    long long total = 0;
    for (int i = 0; i < t; ++i) total += comps[i].size();
    printf("%lld\n", total);
    bool first = true;
    for (int i = 0; i < t; ++i) for (int x : comps[i]) { if (!first) putchar(' '); first = false; printf("%d", x); }
    putchar('\n');
    // second rotation: first positions of merged components in reverse component order
    printf("%d\n", t);
    for (int i = t - 1; i >= 0; --i) printf("%d%c", comps[i][0], i == 0 ? '\n' : ' ');
    return 0;
}
