#include <bits/stdc++.h>
using namespace std;
int n;long long K;vector<vector<int>>g;long long MOD=1000000007LL,ans=1;
void dfs(int v,int p,int depth){
 long long slot=(depth==0?K-1:K-2);int used=0;
 for(int to:g[v])if(to!=p){long long c=slot-used;if(c<=0){ans=0;return;}ans=ans*(c%MOD)%MOD;used++;dfs(to,v,depth+1);}
}
int main(){scanf("%d %lld",&n,&K);g.assign(n,{});
 for(int i=0;i<n-1;i++){int a,b;scanf("%d %d",&a,&b);a--;b--;g[a].push_back(b);g[b].push_back(a);}
 ans=K%MOD;dfs(0,-1,0);printf("%lld\n",ans%MOD);return 0;}
