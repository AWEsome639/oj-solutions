#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int N;if(scanf("%d",&N)!=1)return 0;std::vector<long long> d(N);long long sum=0,mx=0;
for(int i=0;i<N;i++){scanf("%lld",&d[i]);sum+=d[i];if(d[i]>mx)mx=d[i];}
long long mn=2*mx-sum;if(mn<0)mn=0;
printf("%lld\n%lld\n",sum,mn);return 0;}