#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){int s;scanf("%d",&s);vector<string> g(s,string(s,'.'));int r=0,c=0;g[0][0]='*';
 int dr[128]={0},dc[128]={0};dr['R']=0;dc['R']=1;dr['L']=0;dc['L']=-1;dr['D']=1;dc['D']=0;dr['U']=-1;dc['U']=0;bool alive=true;
 auto can=[&](int nr,int nc){if(nr<0||nr>=s||nc<0||nc>=s||g[nr][nc]=='*')return false;int ar[4]={-1,1,0,0},ac[4]={0,0,-1,1};for(int k=0;k<4;k++){int rr=nr+ar[k],cc=nc+ac[k];if(rr==r&&cc==c)continue;if(rr>=0&&rr<s&&cc>=0&&cc<s&&g[rr][cc]=='*')return false;}return true;};
 auto draw=[&](char d,int n){for(int i=0;i<n&&alive;i++){int nr=r+dr[(int)d],nc=c+dc[(int)d];if(!can(nr,nc)){alive=false;return;}r=nr;c=nc;g[r][c]='*';}};
 draw('R',s-1);draw('D',s-1);draw('L',s-1);int k=s-3;char typ='U';
 while(k>0&&alive){if(typ=='U'){draw('U',k);draw('R',2);draw('D',k-2);draw('R',k-2);draw('U',k-2);}else{draw('L',k);draw('D',2);draw('R',k-2);draw('D',k-2);draw('L',k-2);}k-=4;typ=(typ=='U'?'L':'U');}
 for(int i=0;i<s;i++)puts(g[i].c_str());puts("");}return 0;}
