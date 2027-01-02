#include <cstdio>
#include <iostream>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll M,D;ll K;cin>>N>>M>>D>>K;
 ll lim=M*D;ll cnt=0;
 for(int i=0;i<N;i++){ll a;cin>>a;if(a>lim)cnt++;}
 ll use=(K<M?K:M);
 ll ans=cnt-use;if(ans<0)ans=0;
 cout<<ans<<endl;return 0;}
