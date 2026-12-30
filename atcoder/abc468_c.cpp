#include <cstdio>
int N,P[12],Q[12];long long f[12];
long long rankOf(int*a){long long r=0;for(int i=0;i<N;i++){int c=0;for(int j=i+1;j<N;j++)if(a[j]<a[i])c++;r+=(long long)c*f[N-1-i];}return r;}
int main(){if(scanf("%d",&N)!=1)return 0;for(int i=0;i<N;i++)scanf("%d",&P[i]);for(int i=0;i<N;i++)scanf("%d",&Q[i]);
 f[0]=1;for(int i=1;i<=10;i++)f[i]=f[i-1]*i;
 long long rp=rankOf(P),rq=rankOf(Q);long long ans=rq-rp-1;if(ans<0)ans=0;
 printf("%lld\n",ans);return 0;}
