#include <cstdio>
int main(){int n,k;if(scanf("%d %d",&n,&k)!=2)return 0;
long long prev=-1,cur;long long run=0,ans=0;
for(int i=0;i<n;i++){scanf("%lld",&cur);
  if(prev>=0&&cur>prev)run++;else run=1;
  if(run>=k)ans++;
  prev=cur;}
printf("%lld\n",ans);return 0;}
