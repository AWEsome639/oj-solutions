#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,K;
if(!(cin>>N>>K)) return 0;
vector<long long> T(K+1);
vector<long long> P(K+1);
for(int i=1;i<=K;i++) cin>>T[i]>>P[i];
long long sum=0;
for(int i=0;i<N;i++){ long long c; cin>>c; sum+=c; }
int ti=1;
for(int i=1;i<=K;i++) if(T[i]<=sum) ti=i;
long long disc = (long long)((__int128)sum*P[ti]/100);
cout<<sum-disc<<'\n';
return 0;}
