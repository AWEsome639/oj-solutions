#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,K;cin>>N>>K;vector<pair<pair<ll,ll>,int>>v(N);
 for(int i=0;i<N;i++){ll a,b;cin>>a>>b;v[i]={{-(a+b),i},i};}
 sort(v.begin(),v.end());
 vector<int>res;
 for(int i=0;i<K;i++)res.push_back(v[i].second+1);
 sort(res.begin(),res.end());
 for(int i=0;i<K;i++)cout<<res[i]<<"\n";
 return 0;}
