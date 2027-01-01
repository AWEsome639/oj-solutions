#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// SWERC14B - Flowery Trails
// Count every trail that belongs to some shortest path from 0 to P-1,
// sum its length, then double (flowers on both sides).
// Edge (u,v,w) lies on a shortest path iff d0[u]+w+d1[v]==D or
// d0[v]+w+d1[u]==D, where d0 from 0, d1 from P-1, D = d0[P-1].

static const int MAXP = 10005;
static const int MAXT = 500005; // two directions per trail

int head[MAXP], to[MAXT], nxt[MAXT], wt[MAXT], ec;
int EU[MAXT], EV[MAXT], EW[MAXT], ET;
ll d0[MAXP], d1[MAXP];
int P, T;

void addEdge(int u, int v, int w) {
    to[ec] = v; wt[ec] = w; nxt[ec] = head[u]; head[u] = ec++;
}

void dijkstra(int s, ll d[]) {
    for (int i = 0; i < P; i++) d[i] = (ll)1e18;
    priority_queue<pair<ll,int>, vector<pair<ll,int> >, greater<pair<ll,int> > > pq;
    d[s] = 0;
    pq.push(make_pair(0, s));
    while (!pq.empty()) {
        pair<ll,int> cur = pq.top(); pq.pop();
        ll du = cur.first; int x = cur.second;
        if (du != d[x]) continue;
        for (int e = head[x]; e != -1; e = nxt[e]) {
            int y = to[e];
            if (d[y] > du + wt[e]) {
                d[y] = du + wt[e];
                pq.push(make_pair(d[y], y));
            }
        }
    }
}

int main() {
    scanf("%d %d", &P, &T);
    for (int i = 0; i < P; i++) head[i] = -1;
    ET = 0; ec = 0;
    for (int i = 0; i < T; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        EU[ET] = u; EV[ET] = v; EW[ET] = w; ET++;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    dijkstra(0, d0);
    dijkstra(P - 1, d1);
    ll D = d0[P - 1];
    ll sum = 0;
    for (int i = 0; i < ET; i++) {
        int u = EU[i], v = EV[i], w = EW[i];
        if (d0[u] + w + d1[v] == D || d0[v] + w + d1[u] == D) sum += w;
    }
    printf("%lld\n", 2LL * sum);
    return 0;
}
