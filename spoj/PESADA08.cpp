#include <stdio.h>
#include <string.h>
long long fact[11];
int main(){int t,i,j,b,d,cnt,used[10];char m[25];long long pos;fact[0]=1;for(i=1;i<=10;i++)fact[i]=fact[i-1]*i;scanf("%d",&t);while(t--){scanf("%s",m);b=strlen(m);for(i=0;i<10;i++)used[i]=0;pos=1;for(i=0;i<b;i++){d=m[i]-'0';cnt=0;for(j=0;j<d;j++)if(!used[j])cnt++;pos+=cnt*fact[b-1-i];used[d]=1;}printf("%lld\n",pos);}return 0;}
