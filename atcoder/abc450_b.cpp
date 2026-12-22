#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll C[105][105];
int main(){int N;if(scanf("%d",&N)!=1)return 0;for(int i=1;i<=N;i++)for(int j=i+1;j<=N;j++)scanf("%lld",&C[i][j]);
 for(int a=1;a<=N;a++)for(int b=a+1;b<=N;b++)for(int c=b+1;c<=N;c++)if(C[a][b]+C[b][c]<C[a][c]){puts("Yes");return 0;}
 puts("No");return 0;}
