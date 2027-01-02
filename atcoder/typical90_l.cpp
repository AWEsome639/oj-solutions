#include <bits/stdc++.h>
using namespace std;
static int par[4000005],sz[4000005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
void uni(int a,int b){a=find(a);b=find(b);if(a==b)return;if(sz[a]<sz[b])swap(a,b);par[b]=a;sz[a]+=sz[b];}
int main(){int H,W;scanf("%d %d",&H,&W);int Q;scanf("%d",&Q);
 int n=H*W;for(int i=0;i<n;i++){par[i]=i;sz[i]=1;}
 vector<char> red(n,0);
 for(int q=0;q<Q;q++){int t;scanf("%d",&t);
  if(t==1){int r,c;scanf("%d %d",&r,&c);r--;c--;int id=r*W+c;red[id]=1;
   int dr[4]={1,-1,0,0},dc[4]={0,0,1,-1};
   for(int k=0;k<4;k++){int nr=r+dr[k],nc=c+dc[k];if(nr<0||nr>=H||nc<0||nc>=W)continue;if(red[nr*W+nc])uni(id,nr*W+nc);} }
  else{int ra,ca,rb,cb;scanf("%d %d %d %d",&ra,&ca,&rb,&cb);ra--;ca--;rb--;cb--;
   int ida=ra*W+ca,idb=rb*W+cb;
   if(red[ida]&&red[idb]&&find(ida)==find(idb))printf("Yes\n");else printf("No\n");}}
 return 0;}
