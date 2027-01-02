
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct P{ll x,y;};
ll cr(P a,P b,P c){return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);}
int sg(ll v){return (v>0)-(v<0);}
bool onseg(P a,P b,P p){if(cr(a,b,p)!=0)return false;return min(a.x,b.x)<=p.x&&p.x<=max(a.x,b.x)&&min(a.y,b.y)<=p.y&&p.y<=max(a.y,b.y);}
bool inter(P a,P b,P c,P d){
 ll d1=cr(c,d,a),d2=cr(c,d,b),d3=cr(a,b,c),d4=cr(a,b,d);
 if(sg(d1)*sg(d2)<0&&sg(d3)*sg(d4)<0)return true;
 if(onseg(c,d,a)||onseg(c,d,b)||onseg(a,b,c)||onseg(a,b,d))return true;
 return false;}
int main(){P a,b,c,d;if(scanf("%lld %lld %lld %lld %lld %lld %lld %lld",&a.x,&a.y,&b.x,&b.y,&c.x,&c.y,&d.x,&d.y)!=8)return 0;
printf("%s\n",inter(a,b,c,d)?"Yes":"No");return 0;}
