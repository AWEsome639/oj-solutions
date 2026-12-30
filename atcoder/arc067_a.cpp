#include <cstdio>
const long long MOD=1000000007;
int main(){int N;scanf("%d",&N);
 bool isp[1005];for(int i=0;i<=N;i++)isp[i]=true;if(N>=0)isp[0]=false;if(N>=1)isp[1]=false;
 for(int i=2;i*i<=N;i++)if(isp[i])for(int j=i*i;j<=N;j+=i)isp[j]=false;
 long long ans=1;
 for(int p=2;p<=N;p++)if(isp[p]){
  long long e=0;long long q=p;
  while(q<=N){e+=N/q;if(q>N/p)break;q*=p;}
  ans=ans*((e+1)%MOD)%MOD;
 }
 printf("%lld\n",ans);return 0;}
