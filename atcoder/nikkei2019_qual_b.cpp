#include <cstdio>
int main(){int n;char a[128],b[128],c[128];scanf("%d %s %s %s",&n,a,b,c);int ans=0;
for(int i=0;i<n;i++){int d=(a[i]!=b[i])+(b[i]!=c[i])+(a[i]!=c[i]);ans+=d==3?2:(d==0?0:1);}
printf("%d\n",ans);}
