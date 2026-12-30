#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int N;scanf("%d",&N);std::vector<long long>a(N),b(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);for(int i=0;i<N;i++)scanf("%lld",&b[i]);long long best=0;for(int j=0;j<N;j++){long long s=0;for(int i=0;i<=j;i++)s+=a[i];for(int i=j;i<N;i++)s+=b[i];if(s>best)best=s;}printf("%lld\n",best);return 0;}
