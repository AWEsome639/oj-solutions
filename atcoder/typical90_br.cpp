#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 vector<long long>xs(N),ys(N);
 for(int i=0;i<N;i++)scanf("%lld %lld",&xs[i],&ys[i]);
 sort(xs.begin(),xs.end());sort(ys.begin(),ys.end());
 long long mx=xs[N/2],my=ys[N/2],ans=0;
 for(int i=0;i<N;i++)ans+=llabs(xs[i]-mx)+llabs(ys[i]-my);
 printf("%lld\n",ans);return 0;}
