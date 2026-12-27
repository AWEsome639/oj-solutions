#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    string out;
    while(scanf("%d",&N)==1 && N){
        vector<vector<pair<int,int>>> adj(N+1);
        for(int i=1;i<=N;i++){
            int x; char s[10];
            scanf("%d %s",&x,s);
            int w = (s[0]=='f') ? 1 : 0;
            adj[i].push_back({x,w});
            adj[x].push_back({i,w});
        }
        vector<int> color(N+1,-1);
        bool bad=false;
        for(int st=1;st<=N && !bad;st++){
            if(color[st]!=-1) continue;
            queue<int> q; q.push(st); color[st]=0;
            while(!q.empty() && !bad){
                int u=q.front(); q.pop();
                for(auto &e: adj[u]){
                    int v=e.first, w=e.second;
                    if(color[v]==-1){ color[v]=color[u]^w; q.push(v); }
                    else if((color[u]^color[v])!=w){ bad=true; break; }
                }
            }
        }
        out += bad ? "PARADOX\n" : "NOT PARADOX\n";
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
