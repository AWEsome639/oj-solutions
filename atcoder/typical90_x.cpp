#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long K;if(scanf("%d %lld",&N,&K)!=2)return 0;
 vector<long long>A(N),B(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);for(int i=0;i<N;i++)scanf("%lld",&B[i]);
 long long d=0;for(int i=0;i<N;i++)d+=llabs(A[i]-B[i]);
 if(d<=K&&(K-d)%2==0)printf("Yes\n");else printf("No\n");return 0;}
