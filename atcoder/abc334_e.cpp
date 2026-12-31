#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int par[1000005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
void uni(int a,int b){a=find(a);b=find(b);if(a!=b)par[a]=b;}
long long pw(long long a,long long e){long long r=1;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){
    int H,W; scanf("%d %d",&H,&W);
    vector<string> S(H);
    for(int i=0;i<H;i++){char buf[1005];scanf("%s",buf);S[i]=buf;}
    int T=H*W;
    for(int i=0;i<T;i++) par[i]=i;
    int dr[4]={1,-1,0,0},dc[4]={0,0,1,-1};
    for(int i=0;i<H;i++)for(int j=0;j<W;j++) if(S[i][j]=='#'){
        for(int d=0;d<4;d++){int ni=i+dr[d],nj=j+dc[d]; if(ni<0||ni>=H||nj<0||nj>=W)continue; if(S[ni][nj]=='#') uni(i*W+j,ni*W+nj);}
    }
    long long comp=0; long long red=0;
    for(int i=0;i<H;i++)for(int j=0;j<W;j++){
        if(S[i][j]=='#'){ if(find(i*W+j)==i*W+j) comp++; }
        else red++;
    }
    long long s=0;
    int buf[4];
    for(int i=0;i<H;i++)for(int j=0;j<W;j++) if(S[i][j]=='.'){
        int m=0;
        for(int d=0;d<4;d++){int ni=i+dr[d],nj=j+dc[d]; if(ni<0||ni>=H||nj<0||nj>=W)continue; if(S[ni][nj]!='#')continue; int r=find(ni*W+nj); bool dup=false; for(int t=0;t<m;t++) if(buf[t]==r) dup=true; if(!dup) buf[m++]=r;}
        long long add=((comp-m+1)%MOD+MOD)%MOD;
        s=(s+add)%MOD;
    }
    long long ans=s%MOD*pw(red%MOD,MOD-2)%MOD;
    printf("%lld\n",ans);
    return 0;
}
