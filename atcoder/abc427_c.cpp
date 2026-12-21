#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<pair<int,int>> E(M);for(int i=0;i<M;i++){scanf("%d %d",&E[i].first,&E[i].second);E[i].first--;E[i].second--;}
 int best=1e9;for(int mask=0;mask<(1<<N);mask++){int bad=0;for(int i=0;i<M;i++){if(((mask>>E[i].first)&1)==((mask>>E[i].second)&1))bad++;}if(bad<best)best=bad;}printf("%d\n",best);return 0;}
