#include <cstdio>
#include <vector>
#include <queue>
#include <string>
using namespace std;
int n,m;
vector<vector<int>> g;
vector<pair<int,int>> ed;
// 返回 pair<状态, 拓扑序>：0=未确定 1=唯一确定 -1=矛盾
pair<int,string> topo(int cnt){
    vector<int> deg(n,0);
    vector<vector<int>> gg(n);
    for(int i=0;i<cnt;i++){ gg[ed[i].first].push_back(ed[i].second); deg[ed[i].second]++; }
    queue<int> q;
    for(int i=0;i<n;i++) if(deg[i]==0) q.push(i);
    string order; int done=0; bool unique_=true;
    while(!q.empty()){
        if(q.size()>1) unique_=false;
        int u=q.front(); q.pop(); done++;
        order.push_back(char('A'+u));
        for(int v:gg[u]) if(--deg[v]==0) q.push(v);
    }
    if(done<n) return {-1, ""};
    if(unique_) return {1, order};
    return {0, ""};
}
int main(){
    if(scanf("%d %d",&n,&m)!=2)return 0;
    char a[8];
    for(int i=0;i<m;i++){
        if(scanf("%s",a)!=1) return 0;
        ed.push_back({a[0]-'A', a[2]-'A'});
    }
    for(int cnt=1;cnt<=m;cnt++){
        auto r=topo(cnt);
        if(r.first==1){ printf("Sorted sequence determined after %d relations: %s.\n", cnt, r.second.c_str()); return 0; }
        if(r.first==-1){ printf("Inconsistency found after %d relations.\n", cnt); return 0; }
    }
    printf("Sorted sequence cannot be determined.\n");
    return 0;
}
