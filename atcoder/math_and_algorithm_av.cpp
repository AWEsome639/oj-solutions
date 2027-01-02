
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;const ll MOD=1000000007;
struct M{ll a[3][3];};
M mul(M x,M y){M r;memset(&r,0,sizeof(r));for(int i=0;i<3;i++)for(int j=0;j<3;j++){__int128 s=0;for(int k=0;k<3;k++)s+=(__int128)x.a[i][k]*y.a[k][j];r.a[i][j]=(ll)(s%MOD);}return r;}
int main(){ll N;if(scanf("%lld",&N)!=1)return 0;
M r;memset(&r,0,sizeof(r));for(int i=0;i<3;i++)r.a[i][i]=1;
M b;memset(&b,0,sizeof(b));b.a[0][0]=1;b.a[0][1]=1;b.a[0][2]=1;b.a[1][0]=1;b.a[2][1]=1;
ll e=N-3;
while(e>0){if(e&1)r=mul(r,b);b=mul(b,b);e>>=1;}
ll ans=(r.a[0][0]*2+r.a[0][1]+r.a[0][2])%MOD;
printf("%lld\n",ans);return 0;}
