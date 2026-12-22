#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<ll> l(n),r(n);ll L=0,R=0;for(int i=0;i<n;i++){scanf("%lld %lld",&l[i],&r[i]);L+=l[i];R+=r[i];}
 ll best=llabs(L-R);int ans=0;for(int i=0;i<n;i++){ll nd=llabs((L-R)-2*(l[i]-r[i]));if(nd>best){best=nd;ans=i+1;}}printf("%d\n",ans);return 0;}
