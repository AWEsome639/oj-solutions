#include <bits/stdc++.h>
int main(){int N;if(scanf("%d",&N)!=1)return 0;
std::vector<long long> A(N),B(N);
for(int i=0;i<N;i++)scanf("%lld",&A[i]);for(int i=0;i<N;i++)scanf("%lld",&B[i]);
std::sort(A.begin(),A.end());std::sort(B.begin(),B.end(),std::greater<long long>());
long long s=0;for(int i=0;i<N;i++)s+=A[i]*B[i];
printf("%lld\n",s);return 0;}
