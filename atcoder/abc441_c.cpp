#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,K;ll X;if(scanf("%d %d %lld",&N,&K,&X)!=3)return 0;vector<ll>A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);sort(A.rbegin(),A.rend());
 ll s=0;int ans=-1;
 for(int m=N-K+1;m<=N;m++){s+=A[m-1];if(s>=X){ans=m;break;}}
 printf("%d\n",ans);return 0;}
