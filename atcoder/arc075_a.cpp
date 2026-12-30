#include <cstdio>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
int sum=0, mn=1000;
for(int i=0;i<n;i++){int s;scanf("%d",&s);sum+=s; if(s%10!=0) mn=std::min(mn,s);}
if(sum%10!=0) printf("%d\n",sum);
else if(mn==1000) printf("0\n");
else printf("%d\n",sum-mn);
return 0;}
