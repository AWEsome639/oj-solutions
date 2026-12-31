#include <cstdio>
#include <vector>
int main(){
    int n,q; if(scanf("%d %d",&n,&q)!=2) return 0;
    std::vector<int> nxt(n+1,0), prv(n+1,0);
    std::vector<int> buf;
    for(int i=0;i<q;i++){
        int c; scanf("%d",&c);
        if(c==1){ int x,y; scanf("%d %d",&x,&y); nxt[x]=y; prv[y]=x; }
        else if(c==2){ int x,y; scanf("%d %d",&x,&y); nxt[x]=0; prv[y]=0; }
        else { int x; scanf("%d",&x); int h=x; while(prv[h]) h=prv[h];
            buf.clear(); int cur=h; while(cur){ buf.push_back(cur); cur=nxt[cur]; }
            printf("%d",(int)buf.size());
            for(size_t k=0;k<buf.size();k++) printf(" %d",buf[k]);
            printf("\n"); }
    }
    return 0;
}
