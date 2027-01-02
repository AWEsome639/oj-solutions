#include <bits/stdc++.h>
using namespace std;
int main(){int N,M; if(scanf("%d %d",&N,&M)!=2)return 0;
 vector<long long> X(N),P(M); for(int i=0;i<N;i++) scanf("%lld",&X[i]);
 for(int i=0;i<M;i++) scanf("%lld",&P[i]);
 int j=0;
 for(int i=0;i<N;i++){ while(j+1<M && P[j+1] <= X[i]) j++;
   long long d=llabs(X[i]-P[j]);
   if(j+1<M) d=min(d,llabs(P[j+1]-X[i]));
   printf("%lld\n",d);
 }
 return 0;}
