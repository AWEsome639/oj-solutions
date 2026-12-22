#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int> yAtX(N+1);for(int i=0;i<N;i++){int x,y;scanf("%d %d",&x,&y);yAtX[x]=y;}
 int mn=N+1,cnt=0;for(int x=1;x<=N;x++){if(yAtX[x]<mn){cnt++;mn=yAtX[x];}}
 printf("%d\n",cnt);return 0;}
