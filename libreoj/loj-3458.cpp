#include <bits/stdc++.h>
using namespace std;

int dx[4]={-1,0,1,0};
int dy[4]={0,1,0,-1};

int arrowOf(char c){
    if(c=='^') return 0;
    if(c=='>') return 1;
    if(c=='v') return 2;
    if(c=='<') return 3;
    return -1;
}
char dirChar(int d){
    return "^>v<"[d];
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int r,s; cin>>r>>s;
    vector<string> g(r);
    int o=-1,x=-1;
    for(int i=0;i<r;i++){
        cin>>g[i];
        for(int j=0;j<s;j++){
            if(g[i][j]=='o') o=i*s+j;
            if(g[i][j]=='x') x=i*s+j;
        }
    }
    int N=r*s;
    const int INF=1e9;
    vector<int> dist(N,INF), pred(N,-1), pdir(N,-1);
    deque<int> dq;
    dist[o]=0; dq.push_back(o);
    while(!dq.empty()){
        int u=dq.front(); dq.pop_front();
        int ui=u/s, uj=u%s;
        for(int d=0;d<4;d++){
            int ni=ui+dx[d], nj=uj+dy[d];
            if(ni<0||ni>=r||nj<0||nj>=s) continue;
            int v=ni*s+nj;
            int c;
            if(u==o||u==x) c=0;
            else if(g[ui][uj]=='.') c=1;
            else c=(arrowOf(g[ui][uj])==d)?0:1;
            if(dist[v]>dist[u]+c){
                dist[v]=dist[u]+c;
                pred[v]=u; pdir[v]=d;
                if(c==0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    vector<int> chain;
    int cur=x;
    while(cur!=-1){
        chain.push_back(cur);
        if(cur==o) break;
        cur=pred[cur];
    }
    reverse(chain.begin(),chain.end());
    for(int i=0;i+1<(int)chain.size();i++){
        int a=chain[i], b=chain[i+1];
        if(a==o||a==x) continue;
        int ai=a/s, aj=a%s;
        int bi=b/s, bj=b%s;
        for(int d=0;d<4;d++){
            if(ai+dx[d]==bi && aj+dy[d]==bj){ g[ai][aj]=dirChar(d); break; }
        }
    }
    cout<<dist[x]<<"\n";
    for(int i=0;i<r;i++) cout<<g[i]<<"\n";
    return 0;
}
// Time: O(rs), Memory: O(rs)
