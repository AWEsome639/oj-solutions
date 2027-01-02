#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,M;cin>>N>>M;vector<ll>D(N);
 for(int i=0;i<N;i++)cin>>D[i];
 vector<pair<ll,ll>>seg(M);
 for(int i=0;i<M;i++)cin>>seg[i].first>>seg[i].second;
 sort(seg.begin(),seg.end());
 vector<pair<ll,ll>>mg;
 for(int i=0;i<M;i++){if(!mg.empty()&&seg[i].first<=mg.back().second){if(seg[i].second>mg.back().second)mg.back().second=seg[i].second;}else mg.push_back(seg[i]);}
 ll ans=0;
 for(int i=0;i<N;i++){ll d=D[i];int lo=0,hi=(int)mg.size()-1;bool in=false;
  while(lo<=hi){int mid=(lo+hi)/2;if(mg[mid].second<d)lo=mid+1;else if(mg[mid].first>d)hi=mid-1;else{in=true;break;}}
  ans+=in?2*d:d;}
 cout<<ans<<endl;return 0;}
