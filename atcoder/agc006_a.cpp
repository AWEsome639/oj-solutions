#include <cstdio>
#include <cstring>
int main(){int n;char s[205],t[205];if(scanf("%d %s %s",&n,s,t)!=3)return 0;
int best=0;
for(int k=0;k<=n;k++){ if(strncmp(s+k,t,n-k)==0){ best=k; break; } }
printf("%d\n",n+best);return 0;}
