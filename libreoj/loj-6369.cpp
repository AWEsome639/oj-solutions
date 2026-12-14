#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    vector<string> s(n);
    for (int i = 0; i < n; i++) {
        char buf[1005]; scanf("%s", buf);
        s[i] = buf;
    }
    vector<vector<int>> sig(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (s[i][j] == '#') sig[i].push_back(j);

    map<vector<int>, int> id;
    vector<int> rg(n);
    for (int i = 0; i < n; i++) {
        if (!id.count(sig[i])) id[sig[i]] = (int)id.size();
        rg[i] = id[sig[i]];
    }
    vector<set<int>> col(m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (s[i][j] == '#') col[j].insert(rg[i]);

    bool ok = true;
    for (int j = 0; j < m; j++)
        if (col[j].size() > 1) { ok = false; break; }

    // symmetric check: two columns sharing a row must have equal row membership
    vector<vector<int>> colSig(m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (s[i][j] == '#') colSig[j].push_back(i);
    map<vector<int>, int> id2;
    vector<int> cg(m);
    for (int j = 0; j < m; j++) {
        if (!id2.count(colSig[j])) id2[colSig[j]] = (int)id2.size();
        cg[j] = id2[colSig[j]];
    }
    vector<set<int>> row(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (s[i][j] == '#') row[i].insert(cg[j]);
    for (int i = 0; i < n; i++)
        if (row[i].size() > 1) { ok = false; break; }

    printf(ok ? "Yes\n" : "No\n");
    return 0;
}
// Time: O(nm log(nm)), Memory: O(nm)
