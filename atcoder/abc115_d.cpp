#include <cstdio>
int main(){int n;long long x;if(scanf("%d %lld",&n,&x)!=2)return 0;
long long lay[55],pat[55];lay[0]=1;pat[0]=1;
for(int i=1;i<=n;i++){lay[i]=2*lay[i-1]+3;pat[i]=2*pat[i-1]+1;}
long long ans=0;int l=n;long long pos=x;
while(l>0){
  long long h=lay[l-1];
  if(pos==1){break;}
  else if(pos<=1+h){l=l-1;pos=pos-1;}
  else if(pos==2+h){ans+=pat[l-1]+1;break;}
  else if(pos<=2+2*h){ans+=pat[l-1]+1;l=l-1;pos=pos-2-h;}
  else {ans+=pat[l];break;}
}
if(l==0&&pos>=1)ans+=1;
printf("%lld\n",ans);return 0;}
