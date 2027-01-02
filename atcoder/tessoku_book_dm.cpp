#include <cstdio>
int main(){int n;scanf("%d",&n);static long long c[100];for(int i=0;i<n;i++){long long a;scanf("%lld",&a);c[a%100]++;}long long ans=0;for(int r=0;r<100;r++){int s=(100-r)%100;if(r<s)ans+=c[r]*c[s];else if(r==s)ans+=c[r]*(c[r]-1)/2;}printf("%lld\n",ans);return 0;}
