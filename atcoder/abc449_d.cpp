#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll fd2(ll z){if(z>=0)return z/2;return -(((-z)+1)/2);}
ll cntEven(ll p,ll q){if(p>q)return 0;return fd2(q)-fd2(p-1);}
int main(){ll L,R,D,U;if(scanf("%lld %lld %lld %lld",&L,&R,&D,&U)!=4)return 0;ll ans=0;
 for(ll x=L;x<=R;x++){ll a=x<0?-x:x;
   if(a%2==0){ll lo=D>(-a)?D:(-a);ll hi=U<a?U:a;if(lo<=hi)ans+=hi-lo+1;}
   ll hi1=U<(-a-1)?U:(-a-1);ans+=cntEven(D,hi1);
   ll lo2=D>(a+1)?D:(a+1);ans+=cntEven(lo2,U);
 }
 printf("%lld\n",ans);return 0;}
