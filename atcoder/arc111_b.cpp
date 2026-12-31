#include <bits/stdc++.h>
using namespace std;
static int par[400005], present[400005], vcnt[400005], ecnt[400005];
int findp(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    for(int i=1;i<=400000;i++) par[i]=i;
    vector<pair<int,int>> es;
    for(int i=0;i<N;i++){
        int a,b; scanf("%d %d",&a,&b);
        present[a]=1; present[b]=1; es.push_back({a,b});
    }
    for(auto &e: es){ int ra=findp(e.first), rb=findp(e.second); if(ra!=rb) par[ra]=rb; }
    for(int i=1;i<=400000;i++) if(present[i]) vcnt[findp(i)]++;
    for(auto &e: es) ecnt[findp(e.first)]++;
    long long ans=0;
    for(int i=1;i<=400000;i++) if(present[i] && findp(i)==i){
        int v=vcnt[i], e=ecnt[i];
        ans += (e>=v ? v : v-1);
    }
    printf("%lld\n", ans);
    return 0;
}
