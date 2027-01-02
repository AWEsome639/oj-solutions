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
 int N;cin>>N; vector<ll> a(N),o;
 for(int i=0;i<N;i++)cin>>a[i];
 for(int i=0;i<N;i++){ if(o.empty()||o.back()!=a[i])o.push_back(a[i]); }
 for(size_t i=0;i<o.size();i++){ cout<<o[i]<<"\n"; }
 cout<<"\n";return 0;}
