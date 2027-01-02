
#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;vector<int>A(N),B(N);
for(int i=0;i<N;i++)scanf("%d %d",&A[i],&B[i]);
int best=0;
for(int i=0;i<N;i++)for(int j=0;j<N;j++){int lo=A[i],lb=B[j],c=0;
 for(int k=0;k<N;k++)if(A[k]>=lo&&A[k]<=lo+K&&B[k]>=lb&&B[k]<=lb+K)c++;
 best=max(best,c);}
printf("%d\n",best);return 0;}
