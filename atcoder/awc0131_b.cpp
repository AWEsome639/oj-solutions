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
 int N,Q;cin>>N>>Q; map<string,vector<int>> mp;
 for(int i=1;i<=N;i++){string s;cin>>s;mp[s].push_back(i);}
 for(int j=0;j<Q;j++){int L,R;string t;cin>>L>>R>>t;
  auto it=mp.find(t);
  if(it==mp.end()){cout<<0<<"\n";continue;}
  auto &v=it->second;
  int a=lower_bound(v.begin(),v.end(),L)-v.begin();
  int b=upper_bound(v.begin(),v.end(),R)-v.begin();
  cout<<(b-a)<<"\n";}
 return 0;}
