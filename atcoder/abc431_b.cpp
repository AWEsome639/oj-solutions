#include <bits/stdc++.h>
using namespace std;
int main(){int X,N;scanf("%d %d",&X,&N);vector<int>W(N+1);for(int i=1;i<=N;i++)scanf("%d",&W[i]);int Q;scanf("%d",&Q);vector<char>on(N+1,0);long long tot=X;
 for(int i=0;i<Q;i++){int p;scanf("%d",&p);if(on[p]){tot-=W[p];on[p]=0;}else{tot+=W[p];on[p]=1;}printf("%lld\n",tot);}
 return 0;}
