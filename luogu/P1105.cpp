#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;static int H[1005],L[1005],R[1005];
for(int i=1;i<=n;i++)scanf("%d %d %d",&H[i],&L[i],&R[i]);
for(int i=1;i<=n;i++){int resL=0,resR=0;int bestH=-1,bestId=0;
 for(int j=1;j<=n;j++){if(j==i)continue;if(H[j]>=H[i])continue;if(L[j]<L[i]&&L[i]<R[j]){if(H[j]>bestH||(H[j]==bestH&&(bestId==0||j<bestId))){bestH=H[j];bestId=j;}}}
 resL=bestId;
 bestH=-1;bestId=0;
 for(int j=1;j<=n;j++){if(j==i)continue;if(H[j]>=H[i])continue;if(L[j]<R[i]&&R[i]<R[j]){if(H[j]>bestH||(H[j]==bestH&&(bestId==0||j<bestId))){bestH=H[j];bestId=j;}}}
 resR=bestId;
 printf("%d %d\n",resL,resR);}
return 0;}
