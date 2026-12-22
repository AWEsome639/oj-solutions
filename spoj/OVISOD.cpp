#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll gcdll(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){int t;scanf("%d",&t);while(t--){int n;scanf("%d",&n);ll g=0;for(int i=0;i<n;i++){ll x;scanf("%lld",&x);g=gcdll(g,x);}ll ans=0;for(ll d=1;d*d<=g;d++){if(g%d==0){ans+=d;if(d!=g/d)ans+=g/d;}}printf("%lld\n",ans);}return 0;}
