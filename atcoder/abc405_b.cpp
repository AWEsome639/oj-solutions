#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<int> first(M+1,0);for(int i=1;i<=N;i++){int x;scanf("%d",&x);if(!first[x])first[x]=i;}
 int mx=0;for(int v=1;v<=M;v++){if(!first[v]){printf("0\n");return 0;}mx=max(mx,first[v]);}
 printf("%d\n",N-mx+1);return 0;}
