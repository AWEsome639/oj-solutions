#include <cstdio>
#include <algorithm>
int main(){int t;if(scanf("%d",&t)!=1) return 0;
 while(t--){long long n,a,b;scanf("%lld %lld %lld",&n,&a,&b);
  if(a>n){printf("No\n");continue;}
  long long f=n-a;
  long long per=std::min(f,(n+1)/2);
  long long cap=f*per;
  printf(b<=cap?"Yes\n":"No\n");}}
