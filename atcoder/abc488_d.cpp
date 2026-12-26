#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> P(N + 1), indeg(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        cin >> P[i];
        indeg[P[i]]++;
    }

    queue<int> q;
    vector<char> onCycle(N + 1, true);
    for (int i = 1; i <= N; i++) {
        if (indeg[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        onCycle[u] = false;
        int v = P[u];
        if (--indeg[v] == 0) q.push(v);
    }

    vector<vector<int>> rev(N + 1);
    for (int i = 1; i <= N; i++) rev[P[i]].push_back(i);

    vector<int> comp(N + 1, -1), phase(N + 1, 0);
    vector<int> cycleLen;
    vector<int> cycleNodes;
    for (int i = 1; i <= N; i++) {
        if (!onCycle[i] || comp[i] != -1) continue;
        int cid = (int)cycleLen.size();
        vector<int> cyc;
        int cur = i;
        do {
            cyc.push_back(cur);
            cur = P[cur];
        } while (cur != i);
        int L = (int)cyc.size();
        cycleLen.push_back(L);
        for (int j = 0; j < L; j++) {
            comp[cyc[j]] = cid;
            phase[cyc[j]] = j;
            cycleNodes.push_back(cyc[j]);
        }
    }

    vector<int> st = cycleNodes;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        int cid = comp[u];
        int L = cycleLen[cid];
        for (int v : rev[u]) {
            if (comp[v] != -1) continue;
            comp[v] = cid;
            phase[v] = (phase[u] - 1 + L) % L;
            st.push_back(v);
        }
    }

    vector<vector<long long>> cnt(cycleLen.size());
    for (int c = 0; c < (int)cycleLen.size(); c++) {
        cnt[c].assign(cycleLen[c], 0);
    }
    for (int i = 1; i <= N; i++) {
        cnt[comp[i]][phase[i]]++;
    }

    long long ans = 0;
    for (int c = 0; c < (int)cycleLen.size(); c++) {
        for (long long x : cnt[c]) {
            ans += x * (x - 1) / 2;
        }
    }
    cout << ans << "\n";
    return 0;
}
