#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll K;if(scanf("%d %lld",&N,&K)!=2)return 0;vector<vector<ll>>A(N);for(int i=0;i<N;i++){int L;scanf("%d",&L);A[i].resize(L);for(int j=0;j<L;j++)scanf("%lld",&A[i][j]);}
 vector<ll>C(N);for(int i=0;i<N;i++)scanf("%lld",&C[i]);
 ll pref=0;
 for(int i=0;i<N;i++){ll len=(ll)A[i].size();ll block=C[i]*len;if(K<=pref+block){ll off=K-pref-1;printf("%lld\n",A[i][off%len]);return 0;}pref+=block;}
 return 0;}
