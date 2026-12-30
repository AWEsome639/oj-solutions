#include <cstdio>
#include <cstring>
char s[4005];
int main(){int n;if(scanf("%d %s",&n,s)!=2)return 0;
long long r=0,g=0,b=0;for(int i=0;i<n;i++){if(s[i]=='R')r++;else if(s[i]=='G')g++;else b++;}
long long tot=r*g*b;
for(int i=0;i<n;i++)for(int d=1;i+2*d<n;d++){char x=s[i],y=s[i+d],z=s[i+2*d];if(x!=y&&y!=z&&x!=z)tot--;}
printf("%lld\n",tot);return 0;}
