#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<ll>A(N),B(M);for(int i=0;i<N;i++)scanf("%lld",&A[i]);for(int j=0;j<M;j++)scanf("%lld",&B[j]);
 sort(A.begin(),A.end());sort(B.begin(),B.end());int j=0,cnt=0;
 for(int i=0;i<N;i++){if(j<M&&B[j]<=2*A[i]){cnt++;j++;}}
 printf("%d\n",cnt);return 0;}
