#include <cstdio>
int main(){int n,D,H;scanf("%d %d %d",&n,&D,&H);double ans=0;
for(int i=0;i<n;i++){double d,h;scanf("%lf %lf",&d,&h);double v=(h*D-H*d)/(D-d);if(v>ans)ans=v;}
printf("%.10f\n",ans);}
