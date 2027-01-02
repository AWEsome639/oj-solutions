
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;const ll MOD=1000000007;
struct M{ll a[2][2];};
M mul(M x,M y){M r;for(int i=0;i<2;i++)for(int j=0;j<2;j++){__int128 s=0;for(int k=0;k<2;k++)s+=(__int128)x.a[i][k]*y.a[k][j];r.a[i][j]=(ll)(s%MOD);}return r;}
int main(){ll N;if(scanf("%lld",&N)!=1)return 0;
M r{{{1,0},{0,1}}},b{{{2,1},{1,0}}};ll e=N-2;
while(e>0){if(e&1)r=mul(r,b);b=mul(b,b);e>>=1;}
printf("%lld\n",(r.a[0][0]+r.a[0][1])%MOD);return 0;}
