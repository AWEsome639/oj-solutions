#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; long long D;
if(!(cin>>N>>D)) return 0;
vector<pair<long long,long long>> v(N);
for(int i=0;i<N;i++) cin>>v[i].first>>v[i].second;
sort(v.begin(), v.end());
long long ans=0;
int j=0;
long long winSum=0;
for(int i=0;i<N;i++){
  while(v[i].first - v[j].first > D){ winSum-=v[j].second; j++; }
  ans += v[i].second * winSum;
  winSum += v[i].second;
}
cout<<ans<<'\n';
return 0;}
