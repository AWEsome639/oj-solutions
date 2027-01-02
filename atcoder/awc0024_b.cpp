#include <bits/stdc++.h>
using namespace std;
int main(){int N,M,K;if(scanf("%d %d %d",&N,&M,&K)!=3)return 0;vector<char>know(N+1,0);for(int i=1;i<=K;i++)know[i]=1;for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);if(know[a]||know[b])know[a]=know[b]=1;}long long ans=0;for(int i=1;i<=N;i++)if(know[i])ans++;printf("%lld\n",ans);return 0;}