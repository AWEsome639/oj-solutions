#include <cstdio>
#include <cstring>
typedef long long ll;
int main(){char s[100005];scanf("%s",s);ll n=strlen(s),ans=0;for(ll i=0;i<n;i++){if(s[i]=='U')ans+=(n-1-i)+2*i;else ans+=i+2*(n-1-i);}printf("%lld\n",ans);return 0;}
