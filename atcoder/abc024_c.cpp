#include <cstdio>
#include <vector>
int main(){ int n,d,k; if(scanf("%d %d %d",&n,&d,&k)!=3) return 0;
 std::vector<long long> L(d), R(d);
 for(int i=0;i<d;i++) scanf("%lld %lld",&L[i],&R[i]);
 for(int t=0;t<k;t++){ long long s,e; scanf("%lld %lld",&s,&e);
  long long l=s, r=s; int ans=d;
  for(int i=0;i<d;i++){
   if(l<=R[i] && r>=L[i]){ if(L[i]<l) l=L[i]; if(R[i]>r) r=R[i]; }
   if(l<=e && e<=r){ ans=i+1; break; }
  }
  printf("%d\n",ans);
 }
 return 0;}
