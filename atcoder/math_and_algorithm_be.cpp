#include <cstdio>
long long g(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){long long n;int k;scanf("%lld %d",&n,&k);long long v[12];for(int i=0;i<k;i++)scanf("%lld",&v[i]);
long long ans=0;for(int m=1;m<(1<<k);m++){long long l=1;int c=0;int bad=0;for(int i=0;i<k;i++)if(m>>i&1){c++;long long gg=g(l,v[i]);if(l/v[i]>n/gg){bad=1;break;}l=l/gg*v[i];}if(bad)continue;if(c&1)ans+=n/l;else ans-=n/l;}
printf("%lld\n",ans);return 0;}
