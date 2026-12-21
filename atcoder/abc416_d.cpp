#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;scanf("%d",&T);while(T--){int N;ll M;scanf("%d %lld",&N,&M);vector<ll>A(N),B(N);ll sumA=0,sumB=0;for(int i=0;i<N;i++){scanf("%lld",&A[i]);sumA+=A[i];}for(int i=0;i<N;i++){scanf("%lld",&B[i]);sumB+=B[i];}
 sort(A.begin(),A.end());sort(B.begin(),B.end());
 int i=0,j=N-1;ll cnt=0;
 while(i<N&&j>=0){ if(A[i]+B[j]>=M){cnt++;i++;j--;} else i++; }
 printf("%lld\n", sumA+sumB-(ll)cnt*M);
 }
 return 0;}
