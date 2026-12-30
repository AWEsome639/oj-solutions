#include <cstdio>
static int par[10005], h1[10005], h2[10005];
int main(){ int N;
 while(scanf("%d",&N)==1 && N>0){
  for(int i=1;i<=N;i++){ h1[i]=0; h2[i]=0; par[i]=0; }
  for(int i=2;i<=N;i++){ int p; scanf("%d",&p); par[i]=p; }
  for(int i=N;i>=2;i--){ int p=par[i]; int cand=h1[i]+1;
   if(cand>h1[p]){ h2[p]=h1[p]; h1[p]=cand; }
   else if(cand>h2[p]) h2[p]=cand; }
  int diam=0; for(int i=1;i<=N;i++){ int d=h1[i]+h2[i]; if(d>diam) diam=d; }
  printf("%d\n", (diam+1)/2);
 }
 return 0;}
