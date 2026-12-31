#include <cstdio>
#include <vector>
static int par[32];
static int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){
    int T;if(scanf("%d",&T)!=1)return 0;
    for(int tc=0;tc<T;tc++){
        int N,W,M;
        if(scanf("%d %d %d",&N,&W,&M)!=3)return 0;
        std::vector<int> wt(N+1);
        for(int i=1;i<=N;i++)scanf("%d",&wt[i]);
        for(int i=1;i<=N;i++)par[i]=i;
        for(int i=0;i<M;i++){
            int q,w;scanf("%d %d",&q,&w);
            if(q<1||q>N||w<1||w>N)continue;
            int a=find(q),b=find(w);
            if(a!=b)par[a]=b;
        }
        std::vector<std::vector<int> > grp(N+1);
        for(int i=1;i<=N;i++)grp[find(i)].push_back(wt[i]);
        long long total=0;
        for(int r=1;r<=N;r++){
            if(grp[r].empty())continue;
            std::vector<long long> dp(W+1,0);
            dp[0]=1;
            for(size_t i=0;i<grp[r].size();i++){
                int w0=grp[r][i];
                for(int s=W;s>=w0;s--)if(dp[s-w0])dp[s]+=dp[s-w0];
            }
            if(dp[W]>0)total+=dp[W];
        }
        printf("%lld\n",total);
    }
    return 0;
}
