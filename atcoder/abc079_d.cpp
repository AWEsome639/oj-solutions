#include <cstdio>
#include <algorithm>
using namespace std;
int c[10][10];int A[205][205];
int main(){int H,W;scanf("%d %d",&H,&W);
 for(int i=0;i<10;i++)for(int j=0;j<10;j++)scanf("%d",&c[i][j]);
 for(int k=0;k<10;k++)for(int i=0;i<10;i++)for(int j=0;j<10;j++)c[i][j]=min(c[i][j],c[i][k]+c[k][j]);
 long long ans=0;
 for(int i=0;i<H;i++)for(int j=0;j<W;j++){scanf("%d",&A[i][j]);if(A[i][j]>=0)ans+=c[A[i][j]][1];}
 printf("%lld\n",ans);return 0;}
