#include <cstdio>
#include <vector>
#include <queue>
typedef long long ll;
const ll MOD = 998244353LL;
int main(){
    int N,M; ll K;
    if(scanf("%d %d %lld",&N,&M,&K)!=3) return 0;
    std::vector<int> A(M);
    for(int i=0;i<M;i++) scanf("%d",&A[i]);
    std::vector<int> eu(N-1), ev(N-1);
    std::vector<int> head(N+1,-1), nxt(2*(N-1)), to(2*(N-1)), eid(2*(N-1));
    int cnt=0;
    for(int i=0;i<N-1;i++){
        int u,v; scanf("%d %d",&u,&v);
        eu[i]=u; ev[i]=v;
        to[cnt]=v; eid[cnt]=i; nxt[cnt]=head[u]; head[u]=cnt; cnt++;
        to[cnt]=u; eid[cnt]=i; nxt[cnt]=head[v]; head[v]=cnt; cnt++;
    }
    std::vector<ll> ecnt(N-1, 0);
    std::vector<int> pe(N+1), pedge(N+1), dist(N+1);
    for(int i=0;i+1<M;i++){
        int s=A[i], t=A[i+1];
        for(int v=1;v<=N;v++) dist[v]=-1;
        std::queue<int> qu; qu.push(s); dist[s]=0; pe[s]=0; pedge[s]=-1;
        while(!qu.empty()){
            int u=qu.front(); qu.pop();
            if(u==t) break;
            for(int e=head[u]; e!=-1; e=nxt[e]){
                int v=to[e];
                if(dist[v]==-1){ dist[v]=dist[u]+1; pe[v]=u; pedge[v]=eid[e]; qu.push(v); }
            }
        }
        int cur=t;
        while(cur!=s){ ecnt[pedge[cur]]++; cur=pe[cur]; }
    }
    ll T=0;
    for(int i=0;i<N-1;i++) T += ecnt[i];
    ll num = K + T;
    if(num<0 || (num%2)!=0){ printf("0\n"); return 0; }
    ll R = num/2;
    if(R<0 || R>T){ printf("0\n"); return 0; }
    ll zeros=0;
    std::vector<std::pair<ll,int> > items;
    for(int i=0;i<N-1;i++){
        if(ecnt[i]==0) zeros++;
        else items.push_back(std::make_pair(ecnt[i], 1));
    }
    std::vector<ll> dp((size_t)R+1, 0);
    dp[0]=1;
    for(size_t k=0;k<items.size();k++){
        ll w = items[k].first;
        for(ll j=R; j>=w; j--){
            dp[j] = (dp[j] + dp[j-w]) % MOD;
        }
    }
    ll ans = dp[R];
    ll pw = 2;
    while(zeros>0){ if(zeros&1) ans = ans*pw%MOD; pw = pw*pw%MOD; zeros>>=1; }
    printf("%lld\n", ans);
    return 0;
}
