
#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<long long>x(N),y(N);
for(int i=0;i<N;i++)scanf("%lld %lld",&x[i],&y[i]);
double best=1e30;
for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){double dx=(double)(x[i]-x[j]),dy=(double)(y[i]-y[j]);best=min(best,sqrt(dx*dx+dy*dy));}
printf("%.20f\n",best);return 0;}
