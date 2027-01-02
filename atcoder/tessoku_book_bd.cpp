#include <bits/stdc++.h>
typedef long long ll;
int main(){int N,Q;char s[200005];if(scanf("%d %d %s",&N,&Q,s)!=3)return 0;
const ll MOD1=1000000007LL,MOD2=1000000009LL,BASE=1000003LL;
std::vector<ll> h1(N+1,0),h2(N+1,0),p1(N+1,1),p2(N+1,1);
for(int i=0;i<N;i++){h1[i+1]=(h1[i]*BASE+(s[i]-'a'+1))%MOD1;h2[i+1]=(h2[i]*BASE+(s[i]-'a'+1))%MOD2;}
for(int i=1;i<=N;i++){p1[i]=p1[i-1]*BASE%MOD1;p2[i]=p2[i-1]*BASE%MOD2;}
while(Q--){int a,b,c,d;scanf("%d %d %d %d",&a,&b,&c,&d);
 int len=b-a+1;
 ll x1=((h1[b]-h1[a-1]*p1[len])%MOD1+MOD1)%MOD1;
 ll y1=((h1[d]-h1[c-1]*p1[len])%MOD1+MOD1)%MOD1;
 ll x2=((h2[b]-h2[a-1]*p2[len])%MOD2+MOD2)%MOD2;
 ll y2=((h2[d]-h2[c-1]*p2[len])%MOD2+MOD2)%MOD2;
 printf((x1==y1&&x2==y2)?"Yes\n":"No\n");
}
return 0;}
