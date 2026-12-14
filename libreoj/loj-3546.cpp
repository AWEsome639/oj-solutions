#include <bits/stdc++.h>
using namespace std;

const int INF=1e9;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin>>n;
    vector<vector<int>> g(n+1);
    for(int i=0;i<n;i++){
        int u,v; cin>>u>>v;
        g[u].push_back(v); g[v].push_back(u);
    }
    vector<int> deg(n+1);
    for(int i=1;i<=n;i++) deg[i]=g[i].size();
    vector<bool> removed(n+1,false);
    queue<int> q;
    for(int i=1;i<=n;i++) if(deg[i]<=1){ removed[i]=true; q.push(i); }
    while(!q.empty()){
        int u=q.front(); q.pop();
        for(int v:g[u]){
            if(removed[v]) continue;
            deg[v]--;
            if(deg[v]<=1){ removed[v]=true; q.push(v); }
        }
    }
    int c0=-1;
    for(int i=1;i<=n;i++) if(!removed[i]){ c0=i; break; }
    if(c0==-1){ cout<<-1<<"\n"; return 0; }
    vector<int> cycle;
    int prev=-1, cur=c0;
    do{
        cycle.push_back(cur);
        int nxt=-1;
        for(int v:g[cur]) if(!removed[v] && v!=prev){ nxt=v; break; }
        prev=cur; cur=nxt;
    }while(cur!=c0 && cur!=-1);
    int L=cycle.size();

    vector<int> par(n+1,0), order;
    queue<int> bq;
    vector<bool> vis(n+1,false);
    for(int c:cycle){ vis[c]=true; bq.push(c); }
    while(!bq.empty()){
        int u=bq.front(); bq.pop();
        order.push_back(u);
        for(int v:g[u]) if(!vis[v]){
            vis[v]=true; par[v]=u; bq.push(v);
        }
    }

    vector<array<array<int,3>,2>> f(n+1);
    for(int u=1;u<=n;u++) for(int x=0;x<2;x++) for(int k=0;k<3;k++) f[u][x][k]=INF;

    for(int idx=n-1;idx>=0;idx--){
        int u=order[idx];
        vector<int> ch;
        for(int v:g[u]){
            if(removed[u]){ if(v!=par[u]) ch.push_back(v); }
            else { if(removed[v]) ch.push_back(v); }
        }
        for(int x=0;x<2;x++){
            int dp[3]={0,INF,INF};
            for(int v:ch){
                int b0=f[v][0][1-x];
                int b1=f[v][1][1-x];
                int opt0=b0, opt1=b1;
                int ndp[3]={INF,INF,INF};
                for(int k=0;k<3;k++){
                    if(dp[k]>=INF) continue;
                    if(opt0<INF) ndp[k]=min(ndp[k],dp[k]+opt0);
                    if(k+1<3 && opt1<INF) ndp[k+1]=min(ndp[k+1],dp[k]+opt1);
                }
                dp[0]=ndp[0];dp[1]=ndp[1];dp[2]=ndp[2];
            }
            for(int k=0;k<3;k++) if(dp[k]<INF) f[u][x][k]=x+dp[k];
        }
    }

    auto gcost=[&](int c,int x,int t)->int{
        if(t<0||t>2) return INF;
        return f[c][x][t];
    };

    int ans=INF;
    for(int x0=0;x0<2;x0++){
        for(int x1=0;x1<2;x1++){
            int dp[2][2]={{INF,INF},{INF,INF}};
            dp[x0][x1]=0;
            for(int i=1;i<L-1;i++){
                int ndp[2][2]={{INF,INF},{INF,INF}};
                for(int a=0;a<2;a++) for(int b=0;b<2;b++){
                    if(dp[a][b]>=INF) continue;
                    for(int c=0;c<2;c++){
                        int t=1-a-c;
                        int add=gcost(cycle[i],b,t);
                        if(add>=INF) continue;
                        ndp[b][c]=min(ndp[b][c],dp[a][b]+add);
                    }
                }
                memcpy(dp,ndp,sizeof(dp));
            }
            for(int a=0;a<2;a++) for(int b=0;b<2;b++){
                if(dp[a][b]>=INF) continue;
                int tLast=1-a-x0;
                int addLast=gcost(cycle[L-1],b,tLast);
                int t0=1-b-x1;
                int add0=gcost(cycle[0],x0,t0);
                if(addLast>=INF||add0>=INF) continue;
                ans=min(ans,dp[a][b]+addLast+add0);
            }
        }
    }
    cout<<(ans>=INF?-1:ans)<<"\n";
    return 0;
}
// Time: O(n), Memory: O(n)
