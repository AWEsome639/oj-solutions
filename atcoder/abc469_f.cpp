#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int par[200005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int N;scanf("%d",&N);
 vector<int> A(N);int mx=0;
 for(int i=0;i<N;i++){scanf("%d",&A[i]);mx=max(mx,A[i]);par[i]=i;}
 vector<vector<int>> at(mx+1);
 for(int i=0;i<N;i++)at[A[i]].push_back(i);
 ll ans=0;
 for(int d=mx;d>=1;d--){
   int first=-1;
   for(int m=d;m<=mx;m+=d){for(int v:at[m]){
     if(first<0)first=v;
     else{int a=find(first),b=find(v);if(a!=b){par[b]=a;ans+=d;}}
   }}
 }
 printf("%lld\n",ans);return 0;}
