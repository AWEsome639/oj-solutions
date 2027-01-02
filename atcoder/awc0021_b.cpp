#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<long long>P(M+1);for(int j=1;j<=M;j++)scanf("%lld",&P[j]);for(int i=0;i<N;i++){int K;scanf("%d",&K);int best=0;long long bp=-1;for(int k=0;k<K;k++){int c;scanf("%d",&c);if(P[c]>bp||(P[c]==bp&&c<best)){bp=P[c];best=c;}}printf("%d\n",best);}return 0;}