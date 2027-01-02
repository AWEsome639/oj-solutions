#include <bits/stdc++.h>
using namespace std;
static int bit[150005];
void add(int i,int n){for(;i<=n;i+=i&-i)bit[i]++;}
int sum(int i){int s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;}
int main(){int N;if(scanf("%d",&N)!=1)return 0;long long ans=0;
for(int i=1;i<=N;i++){int a;scanf("%d",&a);ans+=sum(N)-sum(a);add(a,N);}
printf("%lld\n",ans);return 0;}
