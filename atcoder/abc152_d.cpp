#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long c[10][10]={0};
for(int a=1;a<=n;a++){int l=a%10,f=a;while(f>=10)f/=10;c[f][l]++;}
long long ans=0;for(int i=1;i<=9;i++)for(int j=1;j<=9;j++)ans+=c[i][j]*c[j][i];
printf("%lld\n",ans);return 0;}
