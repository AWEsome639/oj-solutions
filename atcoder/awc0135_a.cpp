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
 int N;ll R;cin>>N>>R; vector<ll> a(N); ll mn=1LL<<62,sum=0;
 for(int i=0;i<N;i++){cin>>a[i];a[i]+=R;sum+=a[i];if(a[i]<mn)mn=a[i];}
 cout<<sum-mn*N<<"\n";return 0;}
