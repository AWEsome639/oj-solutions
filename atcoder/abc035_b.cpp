#include <cstdio>
#include <cstdlib>
int main(){char s[100005];if(scanf("%s",s)!=1)return 0;int T;if(scanf("%d",&T)!=1)return 0;
long long x=0,y=0,q=0;
for(int i=0;s[i];i++){char c=s[i];
 if(c=='L')x--;else if(c=='R')x++;else if(c=='U')y++;else if(c=='D')y--;else q++;}
long long base=(x<0?-x:x)+(y<0?-y:y);
if(T==1)printf("%lld\n",base+q);
else{long long m=base-q;if(m<0)m=(-m)%2;printf("%lld\n",m);}
return 0;}
