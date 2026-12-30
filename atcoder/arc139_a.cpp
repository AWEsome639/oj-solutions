#include <cstdio>
typedef long long ll;
int main(){
  int n; scanf("%d",&n);
  ll cur=0;
  for(int i=0;i<n;i++){
    ll t; scanf("%lld",&t);
    ll base = 1LL<<t;
    if(i==0){ cur=base; continue; }
    ll x = (cur/base+1)*base;
    if((x/base)%2==0) x += base;
    cur = x;
  }
  printf("%lld\n",cur);
}
