#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];
 long long ans=0;
 for(int r1=0;r1<H;r1++)for(int r2=r1;r2<H;r2++)for(int c1=0;c1<W;c1++)for(int c2=c1;c2<W;c2++){
   bool ok=true;
   for(int i=r1;i<=r2&&ok;i++)for(int j=c1;j<=c2;j++){if(S[i][j]!=S[r1+r2-i][c1+c2-j]){ok=false;break;}}
   if(ok)ans++;
 }
 printf("%lld\n",ans);return 0;}
