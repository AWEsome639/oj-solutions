#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;for(int tc=1;tc<=T;tc++){int n;long long S;scanf("%d %lld",&n,&S);unordered_map<long long,long long> f; f.reserve(n*2+10); long long cnt=0; for(int i=0;i<n;i++){long long x;scanf("%lld",&x);auto it=f.find(S-x); if(it!=f.end())cnt+=it->second; f[x]++;} printf("Case %d: %lld\n",tc,cnt);} return 0;}
