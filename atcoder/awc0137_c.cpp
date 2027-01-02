#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <cmath>
using namespace std;
typedef long long ll;

int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll T;cin>>N>>T; vector<pair<ll,int>> evs; evs.reserve(2*N);
 for(int i=0;i<N;i++){ll s,e;cin>>s>>e;evs.push_back({s,1});evs.push_back({e,-1});}
 sort(evs.begin(),evs.end());
 ll cur=0,best=0;
 for(size_t i=0;i<evs.size();i++){cur+=evs[i].second; if(cur>best)best=cur;}
 cout<<best<<"\n";return 0;}
