#include <cstdio>
#include <cstring>
int main(){int T;if(scanf("%d",&T)!=1)return 0;
 while(T--){int n;char s[2005];if(scanf("%d %s",&n,s)!=2)return 0;
  int ok=0;
  for(int i=1;i<n&&!ok;i++){ int c=strncmp(s,s+i,(size_t)i); if(c<0)ok=1; else if(c==0&&i<n-i)ok=1; }
  printf("%s\n",ok?"Yes":"No");
 }
 return 0;}
