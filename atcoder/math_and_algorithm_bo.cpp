#include <bits/stdc++.h>
typedef long long ll;
int main(){ll N,X,Y;if(scanf("%lld %lld %lld",&N,&X,&Y)!=3)return 0;
for(ll a=1;a<=N;a++)for(ll b=1;b<=N;b++){
  ll lim=X-1-a-b; if(lim<1) continue; if(lim>N) lim=N;
  for(ll c=1;c<=lim;c++){ll d=X-a-b-c; if(d<1||d>N)continue; if(a*b*c*d==Y){printf("Yes\n");return 0;}}
}
printf("No\n");return 0;}
