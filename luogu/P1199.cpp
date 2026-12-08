#include <cstdio>
#include <algorithm>
int main(){int N;if(scanf("%d",&N)!=1)return 0;
static long long m1[1024],m2[1024];for(int i=0;i<N;i++){m1[i]=-1;m2[i]=-1;}
for(int i=0;i<N-1;i++)for(int j=i+1;j<N;j++){long long v;scanf("%lld",&v);
 long long *p1=&m1[i],*p2=&m2[i];if(v>*p1){*p2=*p1;*p1=v;}else if(v>*p2){*p2=v;}
 p1=&m1[j];p2=&m2[j];if(v>*p1){*p2=*p1;*p1=v;}else if(v>*p2){*p2=v;}}
long long best=0;for(int i=0;i<N;i++)if(m2[i]>best)best=m2[i];
printf("1\n%lld\n",best);return 0;}
