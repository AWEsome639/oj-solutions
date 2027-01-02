#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;unordered_map<long long,long long>mp;long long ans=0;
for(int i=0;i<N;i++){long long a;scanf("%lld",&a);ans+=mp[a];mp[a]++;}
printf("%lld\n",ans);return 0;}
