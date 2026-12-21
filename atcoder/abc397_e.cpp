#include <bits/stdc++.h>
using namespace std;
int main(){
 int N,K; scanf("%d %d",&N,&K);
 int n=N*K;
 vector<vector<int>> g(n+1);
 for(int i=0;i<n-1;i++){int u,v;scanf("%d %d",&u,&v);g[u].push_back(v);g[v].push_back(u);}
 if(K==1){printf("Yes\n");return 0;}
 vector<int> par(n+1,0), order; order.reserve(n);
 vector<int> st; st.push_back(1); par[1]=-1;
 while(!st.empty()){int u=st.back();st.pop_back();order.push_back(u);for(int v:g[u])if(v!=par[u]){par[v]=u;st.push_back(v);}}
 vector<int> ret(n+1,0); bool ok=true;
 for(int i=n-1;i>=0;i--){int u=order[i]; int cnt=0; long long sum=0;
   for(int v:g[u]) if(par[v]==u && ret[v]>0){ cnt++; sum+=ret[v]; if(cnt>2){ok=false;break;} }
   if(!ok) break;
   long long L = (cnt==0)? 1 : sum+1;
   if(L==K) ret[u]=0;
   else if(L<K && cnt<=1) ret[u]=(int)L;
   else {ok=false;break;}
 }
 if(ok && ret[1]==0) printf("Yes\n"); else printf("No\n");
 return 0;
}
