#include <cstdio>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<long long> c(100005,0);long long sum=0;
for(int i=0;i<n;i++){int x;scanf("%d",&x);c[x]++;sum+=x;}
int q;scanf("%d",&q);
for(int i=0;i<q;i++){int b,cc;scanf("%d %d",&b,&cc);
 sum+=(long long)(cc-b)*c[b]; c[cc]+=c[b]; c[b]=0; printf("%lld\n",sum);}
return 0;}
