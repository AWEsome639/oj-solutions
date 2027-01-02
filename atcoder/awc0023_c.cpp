#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<long long>pre(N+2,0);for(int i=1;i<=N;i++){long long t;scanf("%lld",&t);pre[i]=pre[i-1]+t;}string out;for(int j=0;j<M;j++){long long s;int l,r;scanf("%lld %d %d",&s,&l,&r);out+=to_string(s+pre[r]-pre[l-1])+"\n";}fputs(out.c_str(),stdout);return 0;}