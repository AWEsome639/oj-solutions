#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,Q;cin>>N>>Q;vector<long long> sc(N+1,0);
for(int q=0;q<Q;q++){int t;cin>>t;
 if(t==1){int a,b;long long v;cin>>a>>b>>v;sc[a]-=v;sc[b]+=v;}
 else if(t==2){int x,l,r;cin>>x>>l>>r;long long ref=sc[x];int c=0;for(int i=l;i<=r;i++)if(sc[i]>ref)c++;cout<<c<<"\n";}
 else {int l,r;long long v;cin>>l>>r>>v;for(int i=l;i<=r;i++)sc[i]+=v;}}
return 0;}
