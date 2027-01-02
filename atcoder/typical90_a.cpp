#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long L;int K;
 if(scanf("%d %lld %d",&N,&L,&K)!=3)return 0;
 vector<long long> A(N);
 for(int i=0;i<N;i++)scanf("%lld",&A[i]);
 long long lo=0,hi=L;
 while(hi-lo>1){long long mid=(lo+hi)/2;
   int cnt=0;long long last=0;
   for(int i=0;i<N;i++){ if(A[i]-last>=mid){cnt++;last=A[i];} }
   if(L-last>=mid)cnt++;
   if(cnt>=K+1)lo=mid;else hi=mid;}
 printf("%lld\n",lo);return 0;}
