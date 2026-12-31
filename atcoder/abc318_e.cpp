#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<int>A(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);
int n=N+2;vector<int>cnt(n,0);vector<long long>sum(n,0);
long long ans=0;
for(int k=0;k<N;k++){int v=A[k];long long c=cnt[v];
 ans+=(long long)k*c-sum[v]-c-c*(c-1)/2;
 sum[v]+=k;cnt[v]++;}
printf("%lld\n",ans);return 0;}
