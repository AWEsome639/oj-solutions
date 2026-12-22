#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<vector<int>> a(N,vector<int>(N,0));int r=0,c=(N-1)/2;
 for(int k=1;k<=N*N;k++){a[r][c]=k;int nr=(r-1+N)%N,nc=(c+1)%N;if(a[nr][nc]==0){r=nr;c=nc;}else{r=(r+1)%N;}}
 for(int i=0;i<N;i++){for(int j=0;j<N;j++)printf("%d%c",a[i][j],j==N-1?'\n':' ');}return 0;}
