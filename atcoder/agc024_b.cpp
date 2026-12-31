#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;vector<int> pos(n+1);for(int i=1;i<=n;i++){int v;cin>>v;pos[v]=i;}int best=0,cur=0;for(int v=1;v<=n;v++){if(v>1&&pos[v]>pos[v-1])cur++;else cur=1;if(cur>best)best=cur;}printf("%d\n",n-best);}
