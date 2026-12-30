#include <cstdio>
typedef unsigned long long ull;
int main(){int t;if(scanf("%d",&t)!=1) return 0;
 while(t--){
  ull n;scanf("%llu",&n);
  int pc=__builtin_popcountll(n);
  int p1=-1,p2=-1;
  for(int i=60;i>=0;i--) if((n>>i)&1ULL){ if(p1<0) p1=i; else if(p2<0) p2=i; }
  long long ans=-1;
  if(pc>=3){
   ull res=0;int need=3;
   for(int i=60;i>=0&&need;i--) if((n>>i)&1ULL){res|=1ULL<<i;need--;}
   ans=(long long)res;
  } else {
   if(p1>=3){ ull v=(1ULL<<(p1-1))|(1ULL<<(p1-2))|(1ULL<<(p1-3)); ans=(long long)v; }
   if(pc==2&&p2>=2){ ull v=(1ULL<<p1)|(1ULL<<(p2-1))|(1ULL<<(p2-2)); if((long long)v>ans) ans=(long long)v; }
  }
  printf("%lld\n",ans);
 }}
