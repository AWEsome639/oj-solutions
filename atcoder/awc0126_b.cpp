#include <cstdio>
#include <iostream>
#include <string>
using namespace std;
const long long MOD=1000000007LL;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 string N;long long K,R;cin>>N>>K>>R;
 if(K>1){cout<<0<<endl;return 0;}
 long long r=0;
 for(size_t i=0;i<N.size();i++)r=(r*10+(N[i]-'0'))%MOD;
 long long ans=(r-2)%MOD;if(ans<0)ans+=MOD;
 cout<<ans<<endl;return 0;}
