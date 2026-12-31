#include <cstdio>
#include <string>
#include <set>
using namespace std;
struct Node{int v;int l,r;};
static Node tr[64];
static int cnt;
static int insertv(int root,int v){
    if(root==-1){ tr[cnt].v=v; tr[cnt].l=-1; tr[cnt].r=-1; return cnt++; }
    if(v<tr[root].v) tr[root].l=insertv(tr[root].l,v);
    else tr[root].r=insertv(tr[root].r,v);
    return root;
}
static string sig(int root){
    if(root==-1) return ".";
    return "(" + sig(tr[root].l) + sig(tr[root].r) + ")";
}
int main(){
    int n,k;
    while(scanf("%d %d",&n,&k)==2){
        set<string> shapes;
        for(int i=0;i<n;i++){
            cnt=0;
            int root=-1;
            for(int j=0;j<k;j++){ int v; scanf("%d",&v); root=insertv(root,v); }
            shapes.insert(sig(root));
        }
        printf("%d\n",(int)shapes.size());
    }
    return 0;
}
