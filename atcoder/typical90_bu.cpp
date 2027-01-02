#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
int N;vector<vector<int>> g;vector<int> col;vector<array<long long,3>> f;vector<int> par,order;
long long comb(int s,int t){
 if(s==2||t==2)return 2;
 if(s==t)return s;
 return 2;}
int main(){scanf("%d",&N);
 g.assign(N+1,{});col.assign(N+1,0);
 for(int i=1;i<=N;i++){char ch;scanf(" %c",&ch);col[i]=(ch=='a')?0:1;}
 for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
 par.assign(N+1,0);order.reserve(N);vector<char> vis(N+1,0);
 vector<int> st{1};vis[1]=1;
 while(!st.empty()){int v=st.back();st.pop_back();order.push_back(v);
  for(int to:g[v])if(!vis[to]){vis[to]=1;par[to]=v;st.push_back(to);}}
 f.assign(N+1,{0,0,0});
 for(int idx=N-1;idx>=0;idx--){int v=order[idx];
  array<long long,3> dp{0,0,0};
  dp[col[v]]=1;
  for(int to:g[v]){if(par[to]!=v)continue;
    array<long long,3> nd{0,0,0};
    for(int s=0;s<3;s++){if(!dp[s])continue;
      // cut
      nd[s]=(nd[s]+dp[s]*f[to][2])%MOD;
      // keep
      for(int t=0;t<3;t++){int u=comb(s,t);nd[u]=(nd[u]+dp[s]*f[to][t])%MOD;}
    }
    dp=nd;
  }
  f[v]=dp;
 }
 printf("%lld\n",f[1][2]%MOD);return 0;}
