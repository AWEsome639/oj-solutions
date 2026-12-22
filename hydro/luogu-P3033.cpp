#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Seg{int type;ll a,b,c;}; // type0 horizontal: y=a, x in [b,c]; type1 vertical: x=a, y in [b,c]
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<Seg> S(N);
 for(int i=0;i<N;i++){ll x1,y1,x2,y2;scanf("%lld %lld %lld %lld",&x1,&y1,&x2,&y2);
   if(y1==y2){S[i]=Seg{0,y1,min(x1,x2),max(x1,x2)};}
   else{S[i]=Seg{1,x1,min(y1,y2),max(y1,y2)};}
 }
 auto inter=[&](const Seg&h,const Seg&v)->bool{ // h horizontal, v vertical
   return h.b<=v.a && v.a<=h.c && v.b<=h.a && h.a<=v.c; };
 vector<int> L,R;for(int i=0;i<N;i++){if(S[i].type==0)L.push_back(i);else R.push_back(i);}
 int nl=L.size(),nr=R.size();
 vector<vector<int>> g(nl);
 for(int i=0;i<nl;i++)for(int j=0;j<nr;j++){if(inter(S[L[i]],S[R[j]]))g[i].push_back(j);}
 vector<int> matchR(nr,-1);
 function<bool(int,vector<char>&)> dfs=[&](int u,vector<char>&vis)->bool{
   for(size_t k=0;k<g[u].size();k++){int v=g[u][k];if(vis[v])continue;vis[v]=1;if(matchR[v]==-1||dfs(matchR[v],vis)){matchR[v]=u;return true;}}
   return false;};
 int match=0;for(int u=0;u<nl;u++){vector<char> vis(nr,0);if(dfs(u,vis))match++;}
 printf("%d\n",N-match);return 0;}
