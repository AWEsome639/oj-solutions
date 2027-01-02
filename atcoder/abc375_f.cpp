#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

int main() {
    int N, M, Q;
    if (scanf("%d %d %d", &N, &M, &Q) != 3) return 0;
    vector<int> eu(M + 1), ev(M + 1);
    vector<ll> ec(M + 1);
    for (int i = 1; i <= M; i++) {
        scanf("%d %d %lld", &eu[i], &ev[i], &ec[i]);
        eu[i]--; ev[i]--;
    }
    vector<char> closed(M + 1, 0);
    struct Qry { int type, a, b; };
    vector<Qry> qs(Q);
    for (int i = 0; i < Q; i++) {
        int t; scanf("%d", &t);
        if (t == 1) { int idx; scanf("%d", &idx); qs[i] = {1, idx, 0}; closed[idx] = 1; }
        else { int x, y; scanf("%d %d", &x, &y); qs[i] = {2, x - 1, y - 1}; }
    }
    // initial graph = roads never closed
    vector<vector<ll>> d(N, vector<ll>(N, INF));
    for (int i = 0; i < N; i++) d[i][i] = 0;
    for (int i = 1; i <= M; i++) {
        if (closed[i]) continue;
        int u = eu[i], v = ev[i];
        if (ec[i] < d[u][v]) { d[u][v] = ec[i]; d[v][u] = ec[i]; }
    }
    for (int k = 0; k < N; k++) {
        for (int i = 0; i < N; i++) {
            if (d[i][k] >= INF) continue;
            ll dik = d[i][k];
            for (int j = 0; j < N; j++) {
                if (d[k][j] >= INF) continue;
                ll nd = dik + d[k][j];
                if (nd < d[i][j]) d[i][j] = nd;
            }
        }
    }
    vector<ll> ans(Q, INF);
    // process backwards: a "1 i" query, seen in reverse, ADDS the road back
    for (int i = Q - 1; i >= 0; i--) {
        if (qs[i].type == 2) {
            ans[i] = d[qs[i].a][qs[i].b];
        } else {
            int u = eu[qs[i].a], v = ev[qs[i].a];
            ll c = ec[qs[i].a];
            if (c < d[u][v]) { d[u][v] = c; d[v][u] = c; }
            int ks[2] = {u, v};
            for (int kk = 0; kk < 2; kk++) {
                int k = ks[kk];
                for (int a = 0; a < N; a++) {
                    if (d[a][k] >= INF) continue;
                    ll dak = d[a][k];
                    for (int b = 0; b < N; b++) {
                        if (d[k][b] >= INF) continue;
                        ll nd = dak + d[k][b];
                        if (nd < d[a][b]) d[a][b] = nd;
                    }
                }
            }
        }
    }
    string out;
    for (int i = 0; i < Q; i++) {
        if (qs[i].type == 2) {
            out += (ans[i] >= INF ? "-1" : to_string(ans[i]));
            out += '\n';
        }
    }
    fputs(out.c_str(), stdout);
    return 0;
}
