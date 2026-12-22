#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;if(n<2){printf("0\n");return 0;}int m=(n+1)/2;vector<bool> comp(m,false);for(int i=1;i<m;i++){long long v=2LL*i+1;if(v*v>n)break;if(!comp[i]){for(long long j=v*v;j<=n;j+=2*v){comp[(size_t)((j-1)/2)]=true;}}}long long cnt=1;for(int i=1;i<m;i++)if(!comp[i])cnt++;printf("%lld\n",cnt);return 0;}
