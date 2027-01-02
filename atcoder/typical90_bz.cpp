#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
 vector<int>c(N+1,0);
 for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);if(a>b)swap(a,b);c[b]++;}
 int ans=0;for(int v=1;v<=N;v++)if(c[v]==1)ans++;
 printf("%d\n",ans);return 0;}
