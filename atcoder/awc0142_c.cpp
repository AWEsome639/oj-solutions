#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,m;ll D,T;scanf("%d %d %lld %lld",&n,&m,&D,&T);
vector<ll> A(n),B(m);
for(int i=0;i<n;i++)scanf("%lld",&A[i]);
for(int j=0;j<m;j++)scanf("%lld",&B[j]);
map<ll,pair<ll,ll>> mp;
for(int i=0;i<n;i++){mp[A[i]].first++;mp[A[i]+D].first--;}
for(int j=0;j<m;j++){mp[B[j]].second++;mp[B[j]+D].second--;}
ll ca=0,cb=0,ans=0;ll prev=1;
for(auto&it:mp){
ll t=it.first;
if(t>prev){ll hi=min(t-1,T);if(hi>=prev&&ca>cb)ans+=hi-prev+1;}
if(t>T)break;
ca+=it.second.first;cb+=it.second.second;
prev=max(prev,t);
if(prev>T)break;
}
printf("%lld\n",ans);return 0;}
