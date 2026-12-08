#include <cstdio>
#include <cstring>
typedef long long ll;
static ll P[128],Q[128];static int R[128],B[128];static int N;static bool isChild[128];
static ll gcd(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
static ll calc(int i){ll lw=(R[i]?calc(R[i]):1);ll rw=(B[i]?calc(B[i]):1);
 ll Lm=P[i]*lw,Rm=Q[i]*rw;ll g=gcd(Lm,Rm);ll L=Lm/g*Rm;
 return L/P[i]+L/Q[i];}
int main(){if(scanf("%d",&N)!=1)return 0;memset(isChild,0,sizeof(isChild));
for(int i=1;i<=N;i++){if(scanf("%lld %lld %d %d",&P[i],&Q[i],&R[i],&B[i])!=4)return 0;if(R[i])isChild[R[i]]=true;if(B[i])isChild[B[i]]=true;}
int root=1;for(int i=1;i<=N;i++)if(!isChild[i])root=i;
printf("%lld\n",calc(root));return 0;}
