#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
static int F[512][512];
int main(){int n;if(scanf("%d",&n)!=1)return 0;
 ll ans=0;
 for(int i=0;i<n;i++){int a;scanf("%d",&a);int ah=a>>9, al=a&511;
   ll s=0;
   for(int h=ah;;h=(h+1)|ah){s+=F[h][al];if(h==511)break;}
   s%=MOD;
   ans=(ans+s)%MOD;
   int val=(int)((s+1)%MOD);
   for(int t=al;;t=(t-1)&al){int v=F[ah][t]+val;if(v>=MOD)v-=MOD;F[ah][t]=v;if(t==0)break;}
 }
 printf("%lld\n",ans);return 0;}
