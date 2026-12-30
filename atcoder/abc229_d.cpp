#include <cstdio>
#include <cstring>
char s[200005];int pre[200005];
int main(){int k;if(scanf("%s %d",s,&k)!=2)return 0;int n=strlen(s);
pre[0]=0;for(int i=0;i<n;i++)pre[i+1]=pre[i]+(s[i]=='.');
int best=0,j=0;for(int i=0;i<n;i++){while(j<=n&&pre[j]-pre[i]<=k)j++;int len=j-i-1;if(len>best)best=len;}
printf("%d\n",best);return 0;}
