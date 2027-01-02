#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll K,P;cin>>N>>K>>P;vector<ll>need;
 for(int i=0;i<N;i++){ll h;cin>>h;if(h>0)need.push_back(0);else need.push_back((-h)/P+1);}
 sort(need.begin(),need.end());
 int fail=0;ll used=0;
 for(ll r:need){if(used+r<=K)used+=r;else fail++;}
 cout<<fail<<endl;return 0;}
