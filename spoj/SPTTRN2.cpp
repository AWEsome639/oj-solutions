#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){int s;scanf("%d",&s);vector<string> g(s,string(s,'.'));int r=0,c=0,dir=0;int dr[4]={1,0,-1,0},dc[4]={0,1,0,-1};g[0][0]='*';
 while(true){bool moved=false;for(int tr=0;tr<4;tr++){int nr=r+dr[dir],nc=c+dc[dir];bool ok=(nr>=0&&nr<s&&nc>=0&&nc<s&&g[nr][nc]!='*');if(ok){int ar[4]={-1,1,0,0},ac[4]={0,0,-1,1};for(int k=0;k<4;k++){int rr=nr+ar[k],cc=nc+ac[k];if(rr==r&&cc==c)continue;if(rr>=0&&rr<s&&cc>=0&&cc<s&&g[rr][cc]=='*'){ok=false;break;}}}if(ok){g[nr][nc]='*';r=nr;c=nc;moved=true;break;}dir=(dir+1)%4;}if(!moved)break;}
 for(int i=0;i<s;i++)puts(g[i].c_str());puts("");}return 0;}
