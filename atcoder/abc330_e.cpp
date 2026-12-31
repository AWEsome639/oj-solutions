#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;scanf("%d %d",&N,&Q);
vector<int>A(N);vector<int>cnt(N+2,0);
for(int i=0;i<N;i++){scanf("%d",&A[i]);if(A[i]<=N)cnt[A[i]]++;}
set<int> miss;for(int v=0;v<=N;v++)if(cnt[v]==0)miss.insert(v);
while(Q--){int i,x;scanf("%d %d",&i,&x);--i;int o=A[i];
 if(o<=N){if(--cnt[o]==0)miss.insert(o);}
 A[i]=x;
 if(x<=N){if(cnt[x]++==0)miss.erase(x);}
 printf("%d\n",*miss.begin());}
return 0;}
