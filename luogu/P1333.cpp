#include <cstdio>
#include <string>
#include <map>
#include <vector>
using namespace std;
int par[500005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
void uni(int a,int b){ int ra=find(a),rb=find(b); if(ra!=rb) par[ra]=rb; }
int main(){
    map<string,int> id;
    vector<pair<int,int>> edges;
    vector<int> deg(500005,0);
    char a[32],b[32];
    int cnt=0;
    while(scanf("%s %s",a,b)==2){
        string sa=a,sb=b;
        if(!id.count(sa)) id[sa]=cnt++;
        if(!id.count(sb)) id[sb]=cnt++;
        int u=id[sa], v=id[sb];
        edges.push_back({u,v});
        deg[u]++; deg[v]++;
    }
    if(cnt==0){ printf("Possible\n"); return 0; }
    for(int i=0;i<cnt;i++) par[i]=i;
    for(auto&e:edges) uni(e.first,e.second);
    // 连通性：所有度数 >0 的点必须同属一个连通块
    int root=-1; bool conn=true;
    for(int i=0;i<cnt;i++){
        if(deg[i]>0){
            if(root<0) root=find(i);
            else if(find(i)!=root){ conn=false; break; }
        }
    }
    if(!conn){ printf("Impossible\n"); return 0; }
    // 奇度点数必须是 0 或 2
    int odd=0;
    for(int i=0;i<cnt;i++) if(deg[i]%2) odd++;
    printf("%s\n", (odd==0||odd==2)?"Possible":"Impossible");
    return 0;
}
