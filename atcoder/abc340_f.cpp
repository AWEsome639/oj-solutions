#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll extgcd(ll a,ll b,ll&x,ll&y){
 if(b==0){x=1;y=0;return a;}
 ll x1,y1;ll g=extgcd(b,a%b,x1,y1);
 x=y1;y=x1-(a/b)*y1;return g;}
int main(){ll X,Y;scanf("%lld %lld",&X,&Y);
 ll u,v;ll g=extgcd(X,Y,u,v);
 ll ag=(g<0?-g:g);
 if(ag>2){printf("-1\n");return 0;}
 ll k=2/g;
 printf("%lld %lld\n",-v*k,u*k);return 0;}
