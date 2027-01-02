#include <bits/stdc++.h>
using namespace std;
int main(){int N; long long M,S; if(scanf("%d %lld %lld",&N,&M,&S)!=3)return 0;
 long long pos=S, refl=0;
 for(int i=0;i<N;i++){ char c[4]; long long a; scanf("%s %lld",c,&a);
  if(a==0) continue;
  char dir=c[0];
  if(dir=='L' && pos==0){ refl++; dir='R'; }
  else if(dir=='R' && pos==M){ refl++; dir='L'; }
  long long u = (dir=='R') ? pos : 2*M - pos;
  long long u2 = u + a;
  refl += (u2-1)/M - u/M;
  long long q = u2 % (2*M);
  pos = (q<=M) ? q : 2*M - q;
 }
 printf("%lld %lld\n",pos,refl); return 0;}
