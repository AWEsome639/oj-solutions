#include <cstdio>
#include <algorithm>
int main(){long long N,L,W;scanf("%lld %lld %lld",&N,&L,&W);long long cur=0,ans=0;for(long long i=0;i<N;i++){long long a;scanf("%lld",&a);if(a>cur){long long g=a-cur;ans+=(g+W-1)/W;}cur=std::max(cur,a+W);}if(cur<L){long long g=L-cur;ans+=(g+W-1)/W;}printf("%lld\n",ans);return 0;}
