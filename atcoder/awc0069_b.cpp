#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,K;cin>>N>>K;vector<long long> v(N);
for(int i=0;i<N;i++){long long T,C;cin>>T>>C;v[i]=T+C;}
sort(v.rbegin(),v.rend());long long ans=0;for(int i=0;i<K;i++)ans+=v[i];
cout<<ans<<"\n";return 0;}
