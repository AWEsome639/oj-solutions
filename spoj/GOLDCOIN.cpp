#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll w[10005], suf[10005], f[10005];
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*24);char buf[48];while(T--){int N,K;scanf("%d %d",&N,&K);for(int i=0;i<N;i++)scanf("%lld",&w[i]);suf[N]=0;for(int i=N-1;i>=0;i--)suf[i]=suf[i+1]+w[i];f[N]=0;for(int i=N-1;i>=0;i--){ll best=0,s=0;for(int t=1;t<=K&&i+t<=N;t++){s+=w[i+t-1];ll cand=s+(suf[i+t]-f[i+t]);if(cand>best)best=cand;}f[i]=best;}int l=sprintf(buf,"%lld %lld\n",f[0],suf[0]-f[0]);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
