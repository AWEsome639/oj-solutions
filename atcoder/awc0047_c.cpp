#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,Q;cin>>N>>Q;vector<long long>A(N+1);for(int i=1;i<=N;i++)cin>>A[i];
vector<long long>bit(N+2,0);
auto add=[&](int i,long long v){for(;i<=N;i+=i&-i)bit[i]+=v;};
auto qry=[&](int i){long long s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;};
for(int j=0;j<Q;j++){int t;cin>>t;if(t==1){int l,r;long long x;cin>>l>>r>>x;add(l,x);if(r+1<=N)add(r+1,-x);}else{int p;cin>>p;cout<<A[p]+qry(p)<<"\n";}}
return 0;}
