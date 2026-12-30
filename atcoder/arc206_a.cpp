#include <cstdio>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1) return 0;
 std::vector<int> a(n+1),tot(n+2,0),seen(n+2,0);
 for(int i=1;i<=n;i++){scanf("%d",&a[i]);if(a[i]<=n+1) tot[a[i]]++;}
 long long ans=1;
 for(int i=1;i<=n;i++){
  if(a[i]<=n+1) seen[a[i]]++;
  if(i==n||a[i+1]!=a[i]){
   int v=a[i];
   long long rest=(n-i);
   if(v<=n+1) rest-=(long long)(tot[v]-seen[v]);
   ans+=rest;
  }
 }
 printf("%lld\n",ans);}
