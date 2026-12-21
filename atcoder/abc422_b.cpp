#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;scanf("%d %d",&H,&W);vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];bool ok=true;int dr[4]={-1,1,0,0},dc[4]={0,0,-1,1};
 for(int i=0;i<H;i++)for(int j=0;j<W;j++){if(S[i][j]!='#')continue;int c=0;for(int k=0;k<4;k++){int ni=i+dr[k],nj=j+dc[k];if(ni>=0&&ni<H&&nj>=0&&nj<W&&S[ni][nj]=='#')c++;}if(c!=2&&c!=4)ok=false;}
 printf("%s\n",ok?"Yes":"No");return 0;}
