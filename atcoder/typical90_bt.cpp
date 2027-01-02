#include <bits/stdc++.h>
using namespace std;
int H,W,N;
vector<string> S;
vector<char> used;
int best=-1;
vector<int> drr={1,-1,0,0},dcc={0,0,1,-1};
void dfs(int s,int v,int len){
  if(len>best&&len>=3){/* return to s possible? */}
  for(int k=0;k<4;k++){
    int nr=v/W+drr[k],nc=v%W+dcc[k];
    if(nr<0||nr>=H||nc<0||nc>=W)continue;
    if(S[nr][nc]=='#')continue;
    int u=nr*W+nc;
    if(u==s){ if(len>=3) best=max(best,len); }
    else if(!used[u]){ used[u]=1; dfs(s,u,len+1); used[u]=0; }
  }
}
int main(){scanf("%d %d",&H,&W);S.resize(H);char buf[100];
 for(int i=0;i<H;i++){scanf("%s",buf);S[i]=buf;}
 N=H*W;used.assign(N,0);
 for(int s=0;s<N;s++){ if(S[s/W][s%W]=='#')continue; used[s]=1; dfs(s,s,1); used[s]=0; }
 printf("%d\n",best);return 0;}
