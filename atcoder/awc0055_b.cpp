#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long P,Q;cin>>N>>P>>Q;vector<pair<long long,long long>>v(N);
for(int i=0;i<N;i++)cin>>v[i].first>>v[i].second;
sort(v.begin(),v.end());
vector<long long>xs(N);for(int i=0;i<N;i++)xs[i]=v[i].first;
auto pick=[&](long long p){
 int k=lower_bound(xs.begin(),xs.end(),p)-xs.begin();
 if(k==0)return 0;
 if(k==N)return N-1;
 long long dl=p-xs[k-1],dr=xs[k]-p;
 return dl<=dr?k-1:k;};
int a=pick(P),b=pick(Q);
long long ans=0;
if(a==b)ans=v[a].second+2;else ans=v[a].second+v[b].second+2;
cout<<ans<<"\n";return 0;}
