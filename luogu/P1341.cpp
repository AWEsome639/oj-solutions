#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
#include <cstring>
using namespace std;
int par[256];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
void uni(int a,int b){ int ra=find(a),rb=find(b); if(ra!=rb) par[ra]=rb; }
bool has[256][256];
int deg[256];
vector<int> stk;
vector<char> ans;
void hier(int u){
    for(int v='A';v<='z';v++){
        while(has[u][v]){
            has[u][v]=has[v][u]=false;
            hier(v);
        }
    }
    ans.push_back((char)u);
}
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    for(int i=0;i<256;i++) par[i]=i;
    char a[8],b[8];
    bool used[256]={false};
    for(int i=0;i<n;i++){
        if(scanf("%s %s",a,b)!=2)return 0;
        int u=(unsigned char)a[0], v=(unsigned char)b[0];
        if(!has[u][v]){ has[u][v]=has[v][u]=true; deg[u]++; deg[v]++; }
        uni(u,v); used[u]=used[v]=true;
    }
    // 奇度点
    int odd=0;
    for(int c='A';c<='z';c++) if(used[c]&&(deg[c]%2)) odd++;
    if(odd!=0 && odd!=2){ printf("No Solution\n"); return 0; }
    // 连通性：所有使用的字母必须同 root
    int root=-1; bool ok=true;
    for(int c='A';c<='z';c++) if(used[c]){
        if(root<0) root=find(c);
        else if(find(c)!=root){ ok=false; break; }
    }
    if(!ok){ printf("No Solution\n"); return 0; }
    // 起点
    int start=-1;
    for(int c='A';c<='z';c++) if(used[c]&&(deg[c]%2)){ start=c; break; }
    if(start<0) for(int c='A';c<='z';c++) if(used[c]){ start=c; break; }
    if(start<0){ printf("No Solution\n"); return 0; }
    hier(start);
    for(int i=(int)ans.size()-1;i>=0;i--) putchar(ans[i]);
    putchar('\n');
    return 0;
}
