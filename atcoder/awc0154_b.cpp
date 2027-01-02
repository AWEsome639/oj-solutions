#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q; if(scanf("%d %d",&N,&Q)!=2)return 0;
 vector<long long> X(N+1),Y(N+1); for(int i=1;i<=N;i++) scanf("%lld %lld",&X[i],&Y[i]);
 vector<long long> cache(N+1,-1);
 for(int k=0;k<Q;k++){int c; scanf("%d",&c);
  if(cache[c]<0){ long long s=0;
   for(int j=1;j<=N;j++){ long long dx=X[c]-X[j], dy=Y[c]-Y[j];
     long long d2=dx*dx+dy*dy; long long d=(long long)sqrtl((long double)d2);
     while((d+1)*(d+1)<=d2) d++; while(d*d>d2) d--; s+=d; }
   cache[c]=s; }
  printf("%lld\n",cache[c]);
 }
 return 0;}
