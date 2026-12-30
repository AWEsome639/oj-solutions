#include <cstdio>
#include <algorithm>
int main(){int n;scanf("%d",&n);static long long A[200005];for(int i=0;i<n;i++)scanf("%lld",A+i);const long long NEG=-(long long)1e18;long long bo=NEG,be=NEG,ans=((n%2==0)?0LL:NEG);for(int i=1;i<=n;i++){long long f=NEG;if(i&1){f=A[i-1];if(be>NEG/2)f=std::max(f,A[i-1]+std::max(0LL,be));}else{if(bo>NEG/2)f=A[i-1]+bo;}if(f>NEG/2){if(i&1)bo=std::max(bo,f);else be=std::max(be,f);}if((i%2)==(n%2)&&f>NEG/2)ans=std::max(ans,f);}printf("%lld\n",ans);return 0;}
