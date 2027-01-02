#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Edge { int to; ll l, d, k, c; };

int main(){
    int N, M;
    if(scanf("%d %d", &N, &M) != 2) return 0;
    vector<vector<Edge> > in(N + 1);
    for(int i = 0; i < M; ++i){
        ll l, d, k, c; int A, B;
        scanf("%lld %lld %lld %lld %d %d", &l, &d, &k, &c, &A, &B);
        Edge e; e.to = A; e.l = l; e.d = d; e.k = k; e.c = c;
        in[B].push_back(e);   /* edge travels A -> B */
    }
    const ll NEG = -1;
    const ll INF = (ll)4e18;
    vector<ll> f(N + 1, NEG);
    f[N] = INF;
    priority_queue<pair<ll,int> > pq;
    pq.push(make_pair(INF, N));
    while(!pq.empty()){
        pair<ll,int> top = pq.top(); pq.pop();
        ll val = top.first; int v = top.second;
        if(val != f[v]) continue;
        for(size_t i = 0; i < in[v].size(); ++i){
            const Edge &e = in[v][i];
            ll limit = val - e.c;                       /* latest departure time */
            ll last = e.l + (e.k - 1) * e.d;            /* last train */
            if(limit < e.l) continue;
            if(limit > last) limit = last;
            ll t = e.l + ((limit - e.l) / e.d) * e.d;
            if(t > f[e.to]){
                f[e.to] = t;
                pq.push(make_pair(t, e.to));
            }
        }
    }
    for(int v = 1; v < N; ++v){
        if(f[v] == NEG) printf("Unreachable\n");
        else printf("%lld\n", f[v]);
    }
    return 0;
}
