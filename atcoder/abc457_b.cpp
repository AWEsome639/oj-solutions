#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<vector<int>> A(N+1);for(int i=1;i<=N;i++){int L;scanf("%d",&L);A[i].resize(L);for(int j=0;j<L;j++)scanf("%d",&A[i][j]);}int X,Y;scanf("%d %d",&X,&Y);printf("%d\n",A[X][Y-1]);return 0;}
