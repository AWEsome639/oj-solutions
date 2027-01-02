#include <bits/stdc++.h>
using namespace std;
int main(){int N,M,K; if(scanf("%d %d %d",&N,&M,&K)!=3)return 0;
 vector<unsigned int> sw(M,0);
 for(int j=0;j<M;j++){ int c; scanf("%d",&c); unsigned int m=0;
  for(int t=0;t<c;t++){int s; scanf("%d",&s); m|=1u<<(s-1);} sw[j]=m; }
 int best=M+1;
 if(K==0) best=0;
 if(best>0){
  unsigned int tot=1u<<M;
  vector<unsigned int> cur(tot,0);
  for(unsigned int mask=1; mask<tot; mask++){
   unsigned int b = mask & (~mask+1u);
   int idx = __builtin_ctz(b);
   cur[mask] = cur[mask^b] ^ sw[idx];
   if(__builtin_popcount(cur[mask])==K){
    int c = __builtin_popcount(mask);
    if(c<best) best=c; }
  }
 }
 if(best>M) puts("-1"); else printf("%d\n",best);
 return 0;}
