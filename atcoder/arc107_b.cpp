#include <cstdio>
#include <algorithm>
using namespace std;
int main(){long long N,K;if(scanf("%lld %lld",&N,&K)!=2)return 0;long long ans=0;for(long long s=2;s<=2*N;s++){long long t=s-K;if(t<2||t>2*N)continue;long long c1=min(s-1,2*N+1-s),c2=min(t-1,2*N+1-t);ans+=c1*c2;}printf("%lld\n",ans);return 0;}
