#include <bits/stdc++.h>
using namespace std;
int main(){int n,k;scanf("%d %d",&n,&k);vector<long long>x(n),y(n);
for(int i=0;i<n;i++)scanf("%lld %lld",&x[i],&y[i]);
long long best=-1;
for(int a=0;a<n;a++)for(int b=0;b<n;b++)for(int c=0;c<n;c++)for(int d=0;d<n;d++){
 long long x1=x[a],x2=x[b],y1=y[c],y2=y[d];
 if(x1>x2||y1>y2)continue;
 int cnt=0;for(int i=0;i<n;i++)if(x[i]>=x1&&x[i]<=x2&&y[i]>=y1&&y[i]<=y2)cnt++;
 if(cnt>=k){long long ar=(x2-x1)*(y2-y1);if(best<0||ar<best)best=ar;}}
printf("%lld\n",best);return 0;}
