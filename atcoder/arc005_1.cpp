#include <cstdio>
#include <cstring>
int main(){int n;if(scanf("%d",&n)!=1)return 0;int cnt=0;
 for(int i=0;i<n;i++){char w[128];if(scanf("%s",w)!=1)break;int L=strlen(w);if(L>0&&w[L-1]=='.')w[L-1]=0;
  if(!strcmp(w,"TAKAHASHIKUN")||!strcmp(w,"Takahashikun")||!strcmp(w,"takahashikun"))cnt++;}
 printf("%d\n",cnt);return 0;}
