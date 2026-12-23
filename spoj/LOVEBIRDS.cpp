#include <cstdio>
int main(){int T;if(scanf("%d",&T)!=1)return 0;int c[1001]={1};for(int n=0;n<1000;n++)for(int i=0;i<=n;i++)c[n+1]=(c[n+1]+c[i]*c[n-i])%1908;while(T--){int n;scanf("%d",&n);printf("%d\n",c[n]);}return 0;}
