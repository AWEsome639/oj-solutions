#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n,s;long long L;
 if(scanf("%d %d %lld",&n,&s,&L)!=3) return 0;
 std::vector<long long> p(n+1,0);
 for(int i=2;i<=n;i++){long long x;scanf("%lld",&x);p[i]=p[i-1]+x;}
 int best=1;
 for(int l=s;l>=1;l--){
  long long left=p[s]-p[l];
  if(2*left>L) break;
  for(int r=s;r<=n;r++){
   long long right=p[r]-p[s];
   long long c=std::min(2*left+right,left+2*right);
   if(c>L) break;
   best=std::max(best,r-l+1);
  }
 }
 for(int r=s;r<=n;r++){
  long long right=p[r]-p[s];
  if(right>L) break;
  for(int l=s;l>=1;l--){
   long long left=p[s]-p[l];
   long long c=std::min(2*left+right,left+2*right);
   if(c>L) break;
   best=std::max(best,r-l+1);
  }
 }
 printf("%d\n",best);}
