#include <bits/stdc++.h>
using namespace std;
int main(){int H,W,N;if(scanf("%d %d %d",&H,&W,&N)!=3)return 0;int A[3][5];for(int i=0;i<H;i++)for(int j=0;j<W;j++)scanf("%d",&A[i][j]);bool in[128]={false};for(int i=0;i<N;i++){int b;scanf("%d",&b);in[b]=true;}int best=0;for(int i=0;i<H;i++){int c=0;for(int j=0;j<W;j++)if(in[A[i][j]])c++;if(c>best)best=c;}printf("%d\n",best);return 0;}
