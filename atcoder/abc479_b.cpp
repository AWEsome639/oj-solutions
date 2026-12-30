#include <cstdio>
int main(){int n;char s[128];scanf("%d %127s",&n,s);
int cur=0,best=0;for(int i=0;i<n;i++){if(s[i]=='R'){cur++;if(cur>best)best=cur;}else cur=0;}
printf("%d\n",best);return 0;}
