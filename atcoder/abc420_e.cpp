#include <bits/stdc++.h>
using namespace std;
int par[200005], sz[200005], bc[200005]; unsigned char blk[200005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;for(int i=1;i<=N;i++){par[i]=i;sz[i]=1;bc[i]=0;blk[i]=0;} string out; out.reserve(Q*4);
 while(Q--){int t;scanf("%d",&t);
   if(t==1){int u,v;scanf("%d %d",&u,&v);int ru=find(u),rv=find(v);if(ru!=rv){if(sz[ru]<sz[rv])swap(ru,rv);par[rv]=ru;sz[ru]+=sz[rv];bc[ru]+=bc[rv];}}
   else if(t==2){int v;scanf("%d",&v);int r=find(v);if(blk[v]){blk[v]=0;bc[r]--;}else{blk[v]=1;bc[r]++;}}
   else{int v;scanf("%d",&v);int r=find(v);if(bc[r]>0)out+="Yes\n";else out+="No\n";}
 }
 fwrite(out.c_str(),1,out.size(),stdout);return 0;}
