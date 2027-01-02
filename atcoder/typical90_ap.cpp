#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
long long dp[100005];
int main(){int K;if(scanf("%d",&K)!=1)return 0;
 if(K%9){printf("0\n");return 0;}
 dp[0]=1;
 for(int i=1;i<=K;i++){long long s=0;for(int d=1;d<=9;d++)if(i-d>=0)s+=dp[i-d];dp[i]=s%MOD;}
 printf("%lld\n",dp[K]%MOD);return 0;}
