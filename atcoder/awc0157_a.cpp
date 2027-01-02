#include <bits/stdc++.h>
using namespace std;
int main(){int N; if(scanf("%d",&N)!=1)return 0;
 vector<int> got(N+1,0); int ans=0;
 for(int i=1;i<=N;i++){int t; scanf("%d",&t); got[t]=1;}
 for(int i=1;i<=N;i++) if(!got[i]) ans++;
 printf("%d\n",ans); return 0;}
