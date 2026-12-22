#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int> taken(M+1,0);
 for(int i=0;i<N;i++){int L;scanf("%d",&L);vector<int> x(L);for(int j=0;j<L;j++)scanf("%d",&x[j]);int ans=0;for(int j=0;j<L;j++){if(!taken[x[j]]){ans=x[j];taken[x[j]]=1;break;}}printf("%d\n",ans);}
 return 0;}
