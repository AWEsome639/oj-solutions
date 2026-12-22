#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int par[400005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<int>L(Q),R(Q);vector<int> co;co.reserve(2*Q+2);co.push_back(1);co.push_back(N+1);
 for(int i=0;i<Q;i++){scanf("%d %d",&L[i],&R[i]);co.push_back(L[i]);co.push_back(R[i]+1);}
 sort(co.begin(),co.end());co.erase(unique(co.begin(),co.end()),co.end());
 int K=co.size()-1;for(int i=0;i<=K;i++)par[i]=i;
 ll white=N;string out;out.reserve(Q*12);
 for(int i=0;i<Q;i++){int li=lower_bound(co.begin(),co.end(),L[i])-co.begin();int ri=lower_bound(co.begin(),co.end(),R[i]+1)-co.begin();
   int x=find(li);while(x<ri){white-=(ll)(co[x+1]-co[x]);par[x]=x+1;x=find(x);}
   out+=to_string(white);out+='\n';}
 fwrite(out.data(),1,out.size(),stdout);return 0;}
