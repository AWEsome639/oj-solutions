#include <bits/stdc++.h>
using namespace std;
const int MAXNODE=500005;
static int ch[MAXNODE][26];
static int xcnt[MAXNODE];
static int suby[MAXNODE];
static char s[500005];
int main(){int Q;if(scanf("%d",&Q)!=1) return 0;int tot=1;long long uncovered=0;
 while(Q--){int T;scanf("%d %s",&T,s);
   if(T==1){ int u=0; bool has=false; for(char *p=s;*p;p++){int x=*p-'a'; if(!ch[u][x]) ch[u][x]=tot++; u=ch[u][x]; if(xcnt[u]>0) has=true; }
     if(!has){ int c=suby[u]; uncovered-=c; int v=0; suby[v]-=c; for(char *p=s;*p;p++){ v=ch[v][*p-'a']; suby[v]-=c; } }
     xcnt[u]++;
   } else { int u=0; bool cov=false; for(char *p=s;*p;p++){int x=*p-'a'; if(!ch[u][x]) ch[u][x]=tot++; u=ch[u][x]; if(xcnt[u]>0) cov=true; }
     if(!cov){ uncovered++; int v=0; suby[v]++; for(char *p=s;*p;p++){ v=ch[v][*p-'a']; suby[v]++; } }
   }
   printf("%lld\n",uncovered);
 }
 return 0;}
