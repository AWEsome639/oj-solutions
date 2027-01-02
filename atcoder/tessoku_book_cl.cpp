#include <bits/stdc++.h>
typedef long long ll;
int main(){int N;ll K;if(scanf("%d %lld",&N,&K)!=2)return 0;
std::vector<ll> A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);
ll ans=0,s=0;int l=0;
for(int r=0;r<N;r++){s+=A[r];
 while(s>K){s-=A[l];l++;}
 ans+=r-l+1;}
printf("%lld\n",ans);return 0;}
