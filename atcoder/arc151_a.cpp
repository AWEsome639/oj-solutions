#include <cstdio>
#include <cstring>
int main(){int n;char S[200005],T[200005];if(scanf("%d %s %s",&n,S,T)!=3)return 0;
 int k=0;for(int i=0;i<n;i++)if(S[i]!=T[i])k++;
 if(k%2){printf("-1\n");return 0;}
 int need=k/2,usedA=0,usedB=0;
 for(int i=0;i<n;i++){
  if(S[i]==T[i]){putchar('0');continue;}
  if(S[i]=='0'){ if(usedA<need){putchar('0');usedA++;} else {putchar('1');usedB++;} }
  else { if(usedB<need){putchar('0');usedB++;} else {putchar('1');usedA++;} }
 }
 putchar('\n');return 0;}
