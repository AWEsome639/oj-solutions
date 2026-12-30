#include <cstdio>
int main(){int n;long long a,b;scanf("%d %lld %lld",&n,&a,&b);static long long A[300005];long long sum=0;for(int i=0;i<n;i++){scanf("%lld",A+i);sum+=A[i];}long long lo=0,hi=sum/n+1;while(hi-lo>1){long long mid=(lo+hi)/2,need=0,have=0;for(int i=0;i<n;i++){if(A[i]<mid)need+=(mid-A[i]+a-1)/a;else have+=(A[i]-mid)/b;}if(need<=have)lo=mid;else hi=mid;}printf("%lld\n",lo);return 0;}
