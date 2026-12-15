#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;

int main(){
    int N,M,L;
    if(scanf("%d %d %d",&N,&M,&L)!=3) return 0;
    vector<int> eu(M+1), ev(M+1), ew(M+1), degh(M+1,-1);
    // compact adjacency linked list
    vector<int> head(N+1,-1), nxt(M+1);
    vector<int> eid(M+1);
    int cnt=0;
    vector<int> sp(L+1);
    // read edges first without path marks; store arrays
    for(int i=1;i<=M;i++){
        scanf("%d %d %d",&eu[i],&ev[i],&ew[i]);
    }
    for(int i=1;i<=L;i++) scanf("%d",&sp[i]);
    vector<char> isPathEdge(M+1,0);
    vector<int> ord(N+1,-1);
    int cur=1; ord[1]=0;
    vector<int> pv(L+1); pv[0]=1;
    vector<ll> pref(L+1,0), suf(L+1,0);
    for(int i=1;i<=L;i++){
        int id=sp[i];
        isPathEdge[id]=1;
        cur=ev[id];
        pv[i]=cur; ord[cur]=i;
        pref[i]=pref[i-1]+ew[id];
    }
    for(int i=L;i>=1;i--){
        suf[i-1]=suf[i]+ew[sp[i]];
    }
    // build adjacency for non-path edges: use arrays to, w, next, id
    vector<int> to(M+1), wt(M+1), ne(M+1);
    int ec=0;
    for(int i=1;i<=M;i++){
        if(isPathEdge[i]) continue;
        int a=eu[i], b=ev[i];
        // keep all non-path edges from any vertex
        to[ec]=b; wt[ec]=ew[i]; ne[ec]=head[a]; eid[ec]=i; head[a]=ec++;
    }
    // reverse reachability pruning: keep only non-path vertices that can reach some path vertex
    vector<int> rhead(N+1,-1), rto(M+1), rne(M+1);
    int rc=0;
    for(int i=1;i<=M;i++){
        if(isPathEdge[i]) continue;
        int a=eu[i], b=ev[i];
        rto[rc]=a; rne[rc]=rhead[b]; rhead[b]=rc++;
    }
    vector<char> useful(N+1,0);
    vector<int> rq;
    rq.reserve(N);
    for(int i=0;i<=L;i++) if(!useful[pv[i]]) { useful[pv[i]]=1; rq.push_back(pv[i]); }
    for(size_t qi=0; qi<rq.size(); qi++){
        int v=rq[qi];
        for(int e=rhead[v]; e!=-1; e=rne[e]){
            int u=rto[e];
            if(useful[u]) continue;
            if(ord[u]>=0) continue; // path vertices are terminals, do not expand backwards through them
            useful[u]=1; rq.push_back(u);
        }
    }
    priority_queue<ll, vector<ll>, greater<ll>> candVal;
    priority_queue<int, vector<int>, greater<int>> candEnd;
    // use single priority_queue of pairs
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> cand;
    vector<ll> dist(N+1, INF);
    vector<char> inq(N+1,0);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    for(int i=1;i<=L;i++){
        int s=pv[i-1];
        ll base=pref[i-1];
        // inject from source path vertex through non-path edges
        for(int e=head[s]; e!=-1; e=ne[e]){
            int v=to[e]; ll nd=base+wt[e];
            int k=ord[v];
            if(k>=0){
                if(k>=i) cand.push(make_pair(nd+suf[k], k));
            } else {
                if(useful[v] && nd<dist[v]) { dist[v]=nd; pq.push(make_pair(nd,v)); }
            }
        }
        // Dijkstra propagation on non-path vertices
        while(!pq.empty()){
            ll d=pq.top().first; int u=pq.top().second; pq.pop();
            if(d!=dist[u]) continue;
            for(int e=head[u]; e!=-1; e=ne[e]){
                int v=to[e]; ll nd=d+wt[e];
                int k=ord[v];
                if(k>=0){
                    if(k>=i) cand.push(make_pair(nd+suf[k], k));
                } else {
                    if(useful[v] && nd<dist[v]) { dist[v]=nd; pq.push(make_pair(nd,v)); }
                }
            }
        }
        while(!cand.empty() && cand.top().second < i) cand.pop();
        if(cand.empty()) puts("-1");
        else printf("%lld\n", cand.top().first);
    }
    return 0;
}
