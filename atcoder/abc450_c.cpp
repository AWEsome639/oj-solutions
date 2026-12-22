#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];
 vector<unsigned char> vis((size_t)H*W,0);vector<int> q;q.reserve((size_t)H*W);
 int ans=0;const int di[4]={-1,1,0,0},dj[4]={0,0,-1,1};
 for(int si=0;si<H;si++)for(int sj=0;sj<W;sj++){
   if(S[si][sj]!='.'||vis[(size_t)si*W+sj])continue;
   q.clear();q.push_back(si*W+sj);vis[(size_t)si*W+sj]=1;bool touch=false;
   for(size_t head=0;head<q.size();head++){int id=q[head];int i=id/W,j=id%W;if(i==0||i==H-1||j==0||j==W-1)touch=true;
     for(int d=0;d<4;d++){int ni=i+di[d],nj=j+dj[d];if(ni<0||ni>=H||nj<0||nj>=W)continue;if(S[ni][nj]!='.'||vis[(size_t)ni*W+nj])continue;vis[(size_t)ni*W+nj]=1;q.push_back(ni*W+nj);}
   }
   if(!touch)ans++;
 }
 printf("%d\n",ans);return 0;}
