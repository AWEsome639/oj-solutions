#include <bits/stdc++.h>
using namespace std;
int N,maxV;
vector<int> V;
vector<vector<int>> ch;

struct DP {
    bool f[101][101];
    DP(){ memset(f,0,sizeof(f)); }
};

int main(){
    scanf("%d",&N);
    V.resize(N+1);
    ch.assign(N+1,{});
    maxV=0;
    for(int i=1;i<=N;i++){scanf("%d",&V[i]);maxV=max(maxV,V[i]);}
    for(int i=0;i<N-1;i++){int a,b;scanf("%d%d",&a,&b);ch[a].push_back(b);}
    vector<DP*> dp(N+1);
    vector<int> order, stk;
    stk.push_back(1);
    while(!stk.empty()){int u=stk.back();stk.pop_back();order.push_back(u);for(int v:ch[u])stk.push_back(v);}
    for(int i=N-1;i>=0;i--){
        int u=order[i];
        bool avail[101][101]; memset(avail,0,sizeof(avail));
        for(int c:ch[u]){
            DP* cd=dp[c];
            for(int a=1;a<=maxV;a++) for(int b=a;b<=maxV;b++)
                if(cd->f[a][b]) avail[a][b]=true;
        }
        bool tile[101][101]; memset(tile,0,sizeof(tile));
        for(int a=1;a<=maxV;a++) for(int b=a;b<=maxV;b++) tile[a][b]=avail[a][b];
        for(int len=1;len<=maxV;len++)
          for(int l=1;l+len-1<=maxV;l++){
            int r=l+len-1;
            for(int k=l;k<r;k++) if(tile[l][k]&&tile[k+1][r]){tile[l][r]=true;break;}
          }
        auto segOK=[&](int x,int y)->bool{
            if(x>y) return true;
            return tile[x][y];
        };
        DP* cur=new DP();
        int v=V[u];
        for(int l=1;l<=v;l++) for(int r=v;r<=maxV;r++)
            if(segOK(l,v-1)&&segOK(v+1,r)) cur->f[l][r]=true;
        dp[u]=cur;
    }
    int ans=0;
    for(int l=1;l<=maxV;l++) for(int r=l;r<=maxV;r++) if(dp[1]->f[l][r]) ans++;
    printf("%d\n",ans);
    return 0;
}
// Time: O(N V^3), Memory: O(N V^2)
