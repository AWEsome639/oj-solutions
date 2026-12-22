#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;ll H;if(scanf("%d %lld",&n,&H)!=2)return 0;vector<ll>a(n+1),pre(n+1,0);for(int i=1;i<=n;i++){scanf("%lld",&a[i]);pre[i]=pre[i-1]+a[i];}ll R=H/3;ll best=0;for(int i=1;i<=n;i++){int L=max(1LL,(ll)i-R);int r=min((ll)n,(ll)i+R);ll s=pre[r]-pre[L-1];if(s>best)best=s;}printf("%lld\n",best);return 0;}
