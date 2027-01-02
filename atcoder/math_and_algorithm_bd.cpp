#include <bits/stdc++.h>
typedef long long ll;
int main(){ll N,K;if(scanf("%lld %lld",&N,&K)!=2)return 0;
ll bad=(N-K+1)*K*K*K-(N-K)*(K-1)*(K-1)*(K-1);
printf("%lld\n",N*N*N-bad);return 0;}
