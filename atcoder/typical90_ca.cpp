#include <bits/stdc++.h>
using namespace std;
long long A[101][101],B[101][101];
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;
 for(int i=0;i<H;i++)for(int j=0;j<W;j++)scanf("%lld",&A[i][j]);
 for(int i=0;i<H;i++)for(int j=0;j<W;j++)scanf("%lld",&B[i][j]);
 long long ops=0;
 for(int i=0;i<H-1;i++)for(int j=0;j<W-1;j++){
   long long need=B[i][j]-A[i][j];
   if(need){A[i][j]+=need;A[i+1][j]+=need;A[i][j+1]+=need;A[i+1][j+1]+=need;ops+=llabs(need);}
 }
 bool ok=true;
 for(int i=0;i<H&&ok;i++)for(int j=0;j<W&&ok;j++)if(A[i][j]!=B[i][j])ok=false;
 if(ok)printf("Yes\n%lld\n",ops);else printf("No\n");return 0;}
