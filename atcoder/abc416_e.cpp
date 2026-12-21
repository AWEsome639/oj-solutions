#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=4000000000000000000LL;
ll d[505][505]; int NN;
inline void relax(int a,int b,ll w){ for(int i=0;i<NN;i++){ ll da=d[i][a]; if(da>=INF) continue; ll base=da+w; if(base>=INF) continue; for(int j=0;j<NN;j++){ ll db=d[b][j]; if(db>=INF) continue; ll nd=base+db; if(nd<d[i][j]) d[i][j]=nd; } } }
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;int H=N;NN=N+1;
 for(int i=0;i<NN;i++)for(int j=0;j<NN;j++)d[i][j]=(i==j)?0:INF;
 for(int i=0;i<M;i++){int a,b;ll c;scanf("%d %d %lld",&a,&b,&c);--a;--b;if(c<d[a][b])d[a][b]=c;if(c<d[b][a])d[b][a]=c;}
 int K;ll T;scanf("%d %lld",&K,&T);for(int i=0;i<K;i++){int x;scanf("%d",&x);--x;d[x][H]=0;d[H][x]=T;}
 for(int k=0;k<NN;k++){for(int i=0;i<NN;i++){if(d[i][k]>=INF)continue;ll dik=d[i][k];for(int j=0;j<NN;j++){ll x=dik+d[k][j];if(x<d[i][j])d[i][j]=x;}}}
 int Q;scanf("%d",&Q);while(Q--){int t;scanf("%d",&t);
   if(t==1){int x,y;ll w;scanf("%d %d %lld",&x,&y,&w);--x;--y;if(w<d[x][y])relax(x,y,w);if(w<d[y][x])relax(y,x,w);}
   else if(t==2){int x;scanf("%d",&x);--x;relax(x,H,0);relax(H,x,T);}
   else{ll s=0;for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(d[i][j]<INF)s+=d[i][j];printf("%lld\n",s);}
 }
 return 0;}
