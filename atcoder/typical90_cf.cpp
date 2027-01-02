#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 static char s[1000005];if(scanf("%s",s)!=1)return 0;
 long long lo=-1,lx=-1,ans=0;
 for(int i=0;i<N;i++){
   if(s[i]=='o')lo=i;else lx=i;
   long long mn=min(lo,lx);
   if(mn>=0)ans+=mn+1;
 }
 printf("%lld\n",ans);return 0;}
