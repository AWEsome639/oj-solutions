#include <bits/stdc++.h>
using namespace std;
int main(){long long N,D,S; if(scanf("%lld %lld %lld",&N,&D,&S)!=3)return 0;
 vector<long long> A(N+1); long long sum=0;
 for(int i=1;i<=N;i++){scanf("%lld",&A[i]); sum+=A[i];}
 long long full=D/N, rem=D%N, tot=full*sum;
 long long pos=S;
 for(long long i=0;i<rem;i++){ tot+=A[pos]; pos++; if(pos>N) pos=1; }
 printf("%lld\n",tot); return 0;}
