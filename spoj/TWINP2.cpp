#include<cstdio>
#define L 18410000
bool c[L+3];int a[100000],b[100000],n=0;
int main(){for(int i=2;i*i<=L+2;i++)if(!c[i])for(long long j=1LL*i*i;j<=L+2;j+=i)c[j]=1;for(int p=2;p+2<=L+2&&n<100000;p++)if(!c[p]&&!c[p+2])a[n]=p,b[n++]=p+2;int T,N;scanf("%d",&T);while(T--){scanf("%d",&N);printf("%d %d\n",a[N-1],b[N-1]);}}
