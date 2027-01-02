#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int par[200005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    int N,M,K; if(scanf("%d %d %d",&N,&M,&K)!=3) return 0;
    vector<tuple<int,int,int>> ed(M);
    for(int i=0;i<M;i++){ int u,v,w; scanf("%d %d %d",&u,&v,&w); --u; --v; ed[i]={w,u,v}; }
    vector<int> A(K),B(K);
    for(int i=0;i<K;i++){ scanf("%d",&A[i]); --A[i]; }
    for(int i=0;i<K;i++){ scanf("%d",&B[i]); --B[i]; }
    vector<int> ca(N,0), cb(N,0);
    for(int i=0;i<K;i++) ca[A[i]]++;
    for(int i=0;i<K;i++) cb[B[i]]++;
    for(int i=0;i<N;i++) par[i]=i;
    sort(ed.begin(),ed.end());
    ll ans=0;
    for(auto&e:ed){
        int w=get<0>(e), u=get<1>(e), v=get<2>(e);
        int ru=find(u), rv=find(v);
        if(ru==rv) continue;
        ll ma=min(ca[ru],cb[rv]), mb=min(ca[rv],cb[ru]);
        ans+=(ll)(ma+mb)*w;
        // merge rv into ru
        int na=ca[ru]+ca[rv]-(int)(ma+mb);
        int nb=cb[ru]+cb[rv]-(int)(ma+mb);
        par[rv]=ru; ca[ru]=na; cb[ru]=nb;
    }
    printf("%lld\n",ans);
    return 0;
}
