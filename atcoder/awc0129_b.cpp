#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll T;cin>>N>>T;vector<pair<ll,ll>>v(N);
 for(int i=0;i<N;i++)cin>>v[i].first>>v[i].second;
 sort(v.begin(),v.end());
 ll prev=0,best=0;
 for(int i=0;i<N;i++){ll g=v[i].first-prev;if(g>best)best=g;prev=max(prev,v[i].second);}
 if(T-prev>best)best=T-prev;
 cout<<best<<endl;return 0;}
