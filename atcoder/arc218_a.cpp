#include <cstdio>
#include <vector>
#include <algorithm>
const long long MOD=998244353;
long long pw(long long b,long long e){long long r=1;b%=MOD;while(e>0){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){int N,M;scanf("%d %d",&N,&M);int maxv=N*M;std::vector<std::vector<int>> occ(maxv+1);static int vals[505];for(int i=0;i<N;i++){for(int j=0;j<M;j++)scanf("%d",vals+j);std::sort(vals,vals+M);int p=0;while(p<M){int q=p;while(q<M&&vals[q]==vals[p])q++;occ[vals[p]].push_back(q-p);p=q;}}long long MN=pw(M,N);long long ans=0;for(int v=1;v<=maxv;v++){if(occ[v].empty())continue;long long prod=pw(M,N-(long long)occ[v].size());for(size_t t=0;t<occ[v].size();t++)prod=prod*(M-occ[v][t])%MOD;ans=(ans+MN-prod)%MOD;}ans=(ans%MOD+MOD)%MOD;printf("%lld\n",ans);return 0;}
