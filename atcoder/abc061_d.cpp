#include <bits/stdc++.h>
using namespace std;
const long long INF = (long long)4e18;
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<int> a(M), b(M);
    vector<long long> c(M);
    vector<vector<int>> radj(N);
    for (int i = 0; i < M; i++) {
        scanf("%d %d %lld", &a[i], &b[i], &c[i]);
        a[i]--; b[i]--;
        c[i] = -c[i]; // minimize -score
        radj[b[i]].push_back(a[i]);
    }
    vector<long long> dist(N, INF);
    dist[0] = 0;
    for (int it = 0; it < N - 1; it++) {
        bool upd = false;
        for (int i = 0; i < M; i++) {
            if (dist[a[i]] == INF) continue;
            long long nd = dist[a[i]] + c[i];
            if (nd < dist[b[i]]) { dist[b[i]] = nd; upd = true; }
        }
        if (!upd) break;
    }
    // nodes still relaxable on the N-th pass
    vector<char> bad(N, 0);
    for (int i = 0; i < M; i++) {
        if (dist[a[i]] == INF) continue;
        if (dist[a[i]] + c[i] < dist[b[i]]) bad[b[i]] = 1;
    }
    // can reach N-1?
    vector<char> reach(N, 0);
    vector<int> st; reach[N - 1] = 1; st.push_back(N - 1);
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        for (int v : radj[u]) if (!reach[v]) { reach[v] = 1; st.push_back(v); }
    }
    for (int i = 0; i < N; i++) if (bad[i] && reach[i]) { printf("inf\n"); return 0; }
    printf("%lld\n", -dist[N - 1]);
    return 0;
}
