#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)1e18;

int main() {
    int J, B, C, N, S;
    vector<ll> d[3];
    while (scanf("%d %d %d %d %d", &J, &B, &C, &N, &S) == 5) {
        if (J == -1) break;
        vector<int> head(J + 1, -1);
        vector<int> nxt(2 * S), to(2 * S), wt(2 * S);
        int ec = 0;
        for (int i = 0; i < S; i++) {
            int a, b, l;
            scanf("%d %d %d", &a, &b, &l);
            to[ec] = b; wt[ec] = l; nxt[ec] = head[a]; head[a] = ec++;
            to[ec] = a; wt[ec] = l; nxt[ec] = head[b]; head[b] = ec++;
        }
        int src[3] = {B, C, N};
        for (int k = 0; k < 3; k++) {
            d[k].assign(J + 1, INF);
            d[k][src[k]] = 0;
            priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
            pq.push(make_pair(0LL, src[k]));
            while (!pq.empty()) {
                pair<ll,int> t = pq.top(); pq.pop();
                int u = t.second;
                if (t.first != d[k][u]) continue;
                for (int e = head[u]; e != -1; e = nxt[e]) {
                    int v = to[e];
                    ll nd = t.first + wt[e];
                    if (nd < d[k][v]) { d[k][v] = nd; pq.push(make_pair(nd, v)); }
                }
            }
        }
        ll dbc = d[0][C], dbn = d[0][N];
        ll bestT = -1, bestC = 0, bestN = 0;
        for (int v = 1; v <= J; v++) {
            if (d[0][v] >= INF) continue;
            if (d[0][v] + d[1][v] != dbc) continue;
            if (d[0][v] + d[2][v] != dbn) continue;
            ll T = d[0][v];
            bool better = false;
            if (T > bestT) better = true;
            else if (T == bestT) {
                ll cc = d[1][v], nn = d[2][v];
                if (cc + nn < bestC + bestN) better = true;
                else if (cc + nn == bestC + bestN && cc < bestC) better = true;
            }
            if (better) { bestT = T; bestC = d[1][v]; bestN = d[2][v]; }
        }
        printf("%lld %lld %lld\n", bestT, bestC, bestN);
    }
    return 0;
}
