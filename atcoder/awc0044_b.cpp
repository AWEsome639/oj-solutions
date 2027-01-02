#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,Q;cin>>N>>Q;vector<long long>pre(N+1,0);
for(int i=1;i<=N;i++){long long a;cin>>a;pre[i]=pre[i-1]+a;}
for(int j=0;j<Q;j++){int l,r;cin>>l>>r;cout<<pre[r]-pre[l-1]<<"\n";}
return 0;}
