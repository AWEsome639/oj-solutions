#include <cstdio>
#include <iostream>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll M;cin>>N>>M;ll ans=0;
 for(int i=0;i<N;i++){ll a;cin>>a;if(a<0)ans+=-a;else if(a>M)ans+=a-M;}
 cout<<ans<<endl;return 0;}
