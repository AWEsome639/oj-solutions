#include <bits/stdc++.h>
using namespace std;
int main(){
 int N,X; if(scanf("%d %d",&N,&X)!=2) return 0;
 vector<int>S(N),C(N),P(N); for(int i=0;i<N;i++) scanf("%d %d %d",&S[i],&C[i],&P[i]);
 int M=1<<N; vector<double> dp((size_t)M*(X+1),0.0);
 for(int x=0;x<=X;x++){
   for(int mask=M-1;mask>=0;mask--){
     double best=0;
     for(int i=0;i<N;i++){ if(mask>>i&1) continue; if(C[i]>x) continue;
       double p=P[i]/100.0;
       double val = p*(S[i] + dp[(size_t)(mask|(1<<i))*(X+1) + (x-C[i])]) + (1-p)*dp[(size_t)mask*(X+1)+(x-C[i])];
       if(val>best) best=val;
     }
     dp[(size_t)mask*(X+1)+x]=best;
   }
 }
 printf("%.9f\n", dp[X]);
 return 0;
}
