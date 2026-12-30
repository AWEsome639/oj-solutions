#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  vector<vector<int> > adj; vector<int> par, ord; vector<long long> dp[62];
  for(int tc=0;tc<T;tc++){
    int N,K; if(scanf("%d %d",&N,&K)!=2) break;
    adj.assign(N, vector<int>());
    for(int i=0;i<N-1;i++){ int a,b; scanf("%d %d",&a,&b); adj[a].push_back(b); adj[b].push_back(a); }
    par.assign(N,-1); ord.clear(); ord.push_back(0); par[0]=-2;
    for(size_t i=0;i<ord.size();i++){
      int u=ord[i];
      for(size_t t=0;t<adj[u].size();t++){ int w=adj[u][t]; if(par[w]==-1){ par[w]=u; ord.push_back(w); } }
    }
    for(int i=0;i<N;i++){ dp[i].assign(K+1,0); }
    long long ans=0;
    for(int idx=N-1;idx>=0;idx--){
      int u=ord[idx];
      vector<long long> cur(K+1,0); cur[0]=1;
      for(size_t t=0;t<adj[u].size();t++){
        int c=adj[u][t]; if(par[c]!=u) continue;
        vector<long long> nx(K+1,0);
        for(int h=0;h<=K;h++) if(cur[h]){
          nx[h]+=cur[h];
          if(cur[h] && h>=0){
            for(int hp=0;hp+h+1<=K;hp++) if(dp[c][hp]){
              int nh = (h>hp+1)? h : hp+1;
              nx[nh]+=cur[h]*dp[c][hp];
            }
          }
        }
        cur.swap(nx);
      }
      for(int h=0;h<=K;h++){ dp[u][h]=cur[h]; ans+=cur[h]; }
    }
    printf("%lld\n",ans);
  }
  return 0;
}
