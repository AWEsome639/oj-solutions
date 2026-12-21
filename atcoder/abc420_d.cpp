#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;vector<string>A(H);for(int i=0;i<H;i++)cin>>A[i];
 int sr=-1,sc=-1,gr=-1,gc=-1;for(int i=0;i<H;i++)for(int j=0;j<W;j++){if(A[i][j]=='S'){sr=i;sc=j;}else if(A[i][j]=='G'){gr=i;gc=j;}}
 vector<int> dist(2*H*W,-1);deque<int> q;int st=((sr*W+sc)<<1);dist[st]=0;q.push_back(st);
 int dr[4]={-1,1,0,0},dc[4]={0,0,-1,1};
 while(!q.empty()){int s=q.front();q.pop_front();int p=s&1;int cell=s>>1;int r=cell/W,c=cell%W;int d=dist[s];
   for(int k=0;k<4;k++){int nr=r+dr[k],nc=c+dc[k];if(nr<0||nr>=H||nc<0||nc>=W)continue;char ch=A[nr][nc];if(ch=='#')continue;if(ch=='x'&&p==0)continue;if(ch=='o'&&p==1)continue;int np=p^(ch=='?');int ns=(((nr*W+nc)<<1)|np);if(dist[ns]==-1){dist[ns]=d+1;q.push_back(ns);}}
 }
 int a0=dist[((gr*W+gc)<<1)|0], a1=dist[((gr*W+gc)<<1)|1]; int ans;
 if(a0<0&&a1<0)ans=-1;else if(a0<0)ans=a1;else if(a1<0)ans=a0;else ans=min(a0,a1);
 printf("%d\n",ans);return 0;}
