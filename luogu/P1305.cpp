#include <cstdio>
#include <map>
using namespace std;
struct Node{ char l,r; };
map<char,Node> tr;
void pre(char c){
    if(c=='*') return;
    putchar(c);
    pre(tr[c].l);
    pre(tr[c].r);
}
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    char buf[8];
    char root=0;
    for(int i=0;i<n;i++){
        if(scanf("%s",buf)!=1) return 0;
        if(root==0) root=buf[0];
        tr[buf[0]].l=buf[1];
        tr[buf[0]].r=buf[2];
    }
    pre(root);
    putchar('\n');
    return 0;
}
