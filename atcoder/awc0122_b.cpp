#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll D;cin>>N>>D;vector<ll>a(N);
 for(int i=0;i<N;i++)cin>>a[i];
 sort(a.begin(),a.end());
 ll ans=0;
 for(int i=1;i<N;i++){ll g=a[i]-a[i-1];if(g>D)ans+=g;}
 cout<<ans<<endl;return 0;}
