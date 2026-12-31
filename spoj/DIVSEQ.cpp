#include <cstdio>
#include <vector>
using namespace std;
static const int MOD=1000000009;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<vector<int> > up(K+1), dn(K+1);
    for(int u=1;u<=K;u++){
        for(int m=u;m<=K;m+=u){
            if(m!=u){ up[m].push_back(u); dn[u].push_back(m); }
            else { up[m].push_back(u); }
        }
    }
    vector<int> dp(K+1,1), nx(K+1,0);
    for(int step=1;step<N;step++){
        for(int v=1;v<=K;v++){
            long long s=0;
            for(size_t i=0;i<up[v].size();i++) s+=dp[up[v][i]];
            for(size_t i=0;i<dn[v].size();i++) s+=dp[dn[v][i]];
            nx[v]=(int)(s%MOD);
        }
        dp.swap(nx);
    }
    long long ans=0;
    for(int v=1;v<=K;v++) ans+=dp[v];
    printf("%lld\n",ans%MOD);
    return 0;
}
