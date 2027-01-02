#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 long long ans=1;
 for(int i=0;i<N;i++){long long s=0;for(int j=0;j<6;j++){long long v;scanf("%lld",&v);s=(s+v)%MOD;}ans=ans*(s%MOD)%MOD;}
 printf("%lld\n",ans);return 0;}
