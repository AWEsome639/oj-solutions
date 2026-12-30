#include <cstdio>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;
typedef unsigned long long ull;
typedef pair<ull,ull> H;
static vector<int> adj[100005];
static int deg[100005], par[100005];
static H hh[100005];
static int order[100005];
static vector<int> centersOf(int n){
    for(int i=1;i<=n;i++) deg[i]=adj[i].size();
    queue<int> q; int rem=n;
    for(int i=1;i<=n;i++) if(deg[i]<=1) q.push(i);
    while(rem>2){
        int sz=q.size(); rem-=sz;
        for(int k=0;k<sz;k++){
            int u=q.front(); q.pop();
            for(int v: adj[u]) if(--deg[v]==1) q.push(v);
        }
    }
    vector<int> cs;
    while(!q.empty()){ cs.push_back(q.front()); q.pop(); }
    if(cs.empty()) cs.push_back(1);
    return cs;
}
static H hashRoot(int n,int root){
    int cnt=0; order[cnt++]=root; par[root]=0;
    for(int i=0;i<cnt;i++){
        int u=order[i];
        for(int v: adj[u]) if(v!=par[u]){ par[v]=u; order[cnt++]=v; }
    }
    for(int i=cnt-1;i>=0;i--){
        int u=order[i];
        vector<H> ch;
        for(int v: adj[u]) if(v!=par[u]) ch.push_back(hh[v]);
        sort(ch.begin(),ch.end());
        ull h1=1469598103934665603ULL, h2=1099511628211ULL;
        for(auto &p: ch){
            h1 = h1*1000003ULL + p.first + 12345ULL;
            h2 = h2*1000033ULL + p.second + 54321ULL;
        }
        ull sz=ch.size()*2+1;
        h1 = h1*1000000007ULL + sz;
        h2 = h2*998244353ULL + sz;
        hh[u]=make_pair(h1,h2);
    }
    return hh[root];
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    int buf[2][100005];
    while(T--){
        int n; scanf("%d",&n);
        for(int i=1;i<=n;i++){ adj[i].clear(); deg[i]=0; }
        int cnt=0;
        for(int i=0;i<2*(n-1);i++){
            int x,y; scanf("%d %d",&x,&y);
            if(i<n-1){
                adj[x].push_back(y); adj[y].push_back(x);
            }
            else{
                buf[0][cnt]=x; buf[1][cnt]=y; cnt++;
            }
        }
        vector<int> c1=centersOf(n);
        H best1; bool f1=false;
        for(int c: c1){ H h=hashRoot(n,c); if(!f1||h<best1){best1=h;f1=true;} }
        vector<H> keep; // save hashes
        // rebuild second tree
        for(int i=1;i<=n;i++){ adj[i].clear(); deg[i]=0; }
        for(int i=0;i<cnt;i++){ adj[buf[0][i]].push_back(buf[1][i]); adj[buf[1][i]].push_back(buf[0][i]); }
        vector<int> c2=centersOf(n);
        H best2; bool f2=false;
        for(int c: c2){ H h=hashRoot(n,c); if(!f2||h<best2){best2=h;f2=true;} }
        printf("%s\n", (c1.size()==c2.size() && best1==best2)?"YES":"NO");
    }
    return 0;
}
