#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
bool isPalBase(ll x,int A){ int d[64],n=0; while(x>0){d[n++]=x%A;x/=A;} for(int i=0;i<n/2;i++) if(d[i]!=d[n-1-i]) return false; return true; }
ll makePal(ll prefix,int len){ ll p=prefix; if(len%2) p/=10; ll r=prefix; while(p>0){ r=r*10+p%10; p/=10; } return r; }
int main(){int A; ll N; scanf("%d %lld",&A,&N); ll ans=0;
 for(int len=1;len<=12;len++){ int half=(len+1)/2; ll lo=1; for(int i=1;i<half;i++) lo*=10; ll hi=lo*10;
   for(ll pre=lo; pre<hi; pre++){ ll pal=makePal(pre,len); if(pal>N) break; if(isPalBase(pal,A)) ans+=pal; } }
 printf("%lld\n",ans); return 0;}
