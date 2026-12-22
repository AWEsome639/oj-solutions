#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 lll;
ll gcdll(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){ll P,M,N;scanf("%lld %lld %lld",&P,&M,&N);ll A=M,B=7*N;ll g=gcdll(A,B);ll a=A/g,b=B/g;lll F=(lll)a*b-a-b;ll Q=P/g;ll ans;
 if((lll)Q>=F){ans=P-(ll)g*Q;} else {ll best=0;if(Q/b<=Q/a){for(ll j=0;j<=Q/b;j++){ll k=j*b+((Q-j*b)/a)*a;if(k>best)best=k;}}else{for(ll i=0;i<=Q/a;i++){ll k=i*a+((Q-i*a)/b)*b;if(k>best)best=k;}}ans=P-(ll)g*best;}
 printf("%lld\n",ans);}return 0;}
