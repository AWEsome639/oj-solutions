#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<int> par;
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int N,Q;cin>>N>>Q;vector<ll>C(N+1),a(N+1,0);
 for(int i=1;i<=N;i++)cin>>C[i];
 par.resize(N+2);for(int i=0;i<=N+1;i++)par[i]=i;
 for(int j=0;j<Q;j++){int t;cin>>t;
  if(t==1){ll V;cin>>V;
   int i=find(1);
   while(V>0&&i<=N){
    ll add=min(V,C[i]-a[i]);a[i]+=add;V-=add;
    if(a[i]==C[i]){par[i]=find(i+1);}
    i=find(i+1);
   }
  } else {int k;cin>>k;cout<<a[k]<<"\n";}
 }
 return 0;}
