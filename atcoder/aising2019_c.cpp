#include <bits/stdc++.h>
using namespace std;
int par[160005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    int H,W; cin>>H>>W;
    vector<string> S(H);
    for(int i=0;i<H;i++) cin>>S[i];
    int tot=H*W;
    for(int i=0;i<tot;i++) par[i]=i;
    for(int i=0;i<H;i++) for(int j=0;j<W;j++){
        int u=i*W+j;
        if(i+1<H && S[i][j]!=S[i+1][j]){ int a=find(u), b=find(u+W); if(a!=b) par[a]=b; }
        if(j+1<W && S[i][j]!=S[i][j+1]){ int a=find(u), b=find(u+1); if(a!=b) par[a]=b; }
    }
    vector<long long> cb(tot,0), cw(tot,0);
    for(int i=0;i<H;i++) for(int j=0;j<W;j++){
        int r=find(i*W+j);
        if(S[i][j]=='#') cb[r]++; else cw[r]++;
    }
    long long ans=0;
    for(int i=0;i<tot;i++) ans += cb[i]*cw[i];
    cout << ans << "\n";
    return 0;
}
