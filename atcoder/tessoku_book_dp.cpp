#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int>cnt(N+1,0);
for(int i=0;i<M;i++){int a;scanf("%d",&a);cnt[a]++;}
for(int i=1;i<=N;i++)printf("%d\n",M-cnt[i]);return 0;}
