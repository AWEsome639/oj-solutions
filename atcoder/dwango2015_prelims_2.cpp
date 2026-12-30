#include <cstdio>
int main(){char s[100005];if(scanf("%s",s)!=1)return 0;
int n=0;while(s[n])n++;
long long ans=0;
int i=0;
while(i+1<n){
 if(s[i]=='2'&&s[i+1]=='5'){
  long long k=0;
  while(i+1<n&&s[i]=='2'&&s[i+1]=='5'){k++;i+=2;}
  ans+=k*(k+1)/2;
 }else i++;}
printf("%lld\n",ans);
return 0;}
