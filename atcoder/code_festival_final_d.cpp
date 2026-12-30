#include <cstdio>
static long long combCap(long long y,int k,long long cap){long long r=1;for(int t=1;t<=k;t++){r=r*(y-t+1)/t;if(r>cap)return cap+1;}return r;}
int main(){long long A;scanf("%lld",&A);if(A==1){printf("1 1\n");return 0;}for(int k=33;k>=1;k--){long long lo=k+1,hi=k+1;while(combCap(hi,k,A)<=A&&hi<2000000001LL){hi*=2;}long long l=lo,h=hi;while(l<h){long long m=(l+h)/2;if(combCap(m,k,A)>=A)h=m;else l=m+1;}if(combCap(l,k,A)==A){printf("%lld %d\n",l+1,k+1);return 0;}}printf("-1 -1\n");return 0;}
