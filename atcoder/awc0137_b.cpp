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
 int N,Q;cin>>N>>Q; vector<ll> a(N+1); ll sum=0;
 for(int i=1;i<=N;i++){cin>>a[i];sum+=a[i];}
 for(int j=0;j<Q;j++){int x;ll y;cin>>x>>y;sum+=y-a[x];a[x]=y;cout<<sum<<"\n";}
 return 0;}
