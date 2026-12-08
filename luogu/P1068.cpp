#include <cstdio>
#include <algorithm>
struct P{int k,s;};
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;static P a[5005];
for(int i=0;i<n;i++)scanf("%d %d",&a[i].k,&a[i].s);
std::sort(a,a+n,[](const P&x,const P&y){if(x.s!=y.s)return x.s>y.s;return x.k<y.k;});
int idx=(int)(m*1.5);if(idx<1)idx=1;if(idx>n)idx=n;
int cutoff=a[idx-1].s;int cnt=0;for(int i=0;i<n;i++)if(a[i].s>=cutoff)cnt++;
printf("%d %d\n",cutoff,cnt);
for(int i=0;i<n&&a[i].s>=cutoff;i++)printf("%d %d\n",a[i].k,a[i].s);
return 0;}
