#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>P(N+1);for(int i=1;i<=N;i++)scanf("%d",&P[i]);
 vector<char> vis(N+1,0);ll ans=0;
 for(int i=1;i<=N;i++){if(vis[i])continue;int len=0,u=i;while(!vis[u]){vis[u]=1;len++;u=P[u];}ans+=(ll)len*(len-1)/2;}
 printf("%lld\n",ans);return 0;}
