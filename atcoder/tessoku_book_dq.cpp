#include <bits/stdc++.h>
using namespace std;
static int A[505][505];
int main(){int N;if(scanf("%d",&N)!=1)return 0;
for(int i=0;i<N;i++)for(int j=0;j<N;j++)scanf("%d",&A[i][j]);
vector<int>perm(N);for(int i=0;i<N;i++)perm[i]=i;
int Q;scanf("%d",&Q);
while(Q--){int t,x,y;scanf("%d %d %d",&t,&x,&y);if(t==1)swap(perm[x-1],perm[y-1]);else printf("%d\n",A[perm[x-1]][y-1]);}
return 0;}
