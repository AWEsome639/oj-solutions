#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
static char buf[30000000];
static int pos=0, len=0;
static int nxtInt(){
    while(pos<len){
        char c=buf[pos];
        if(c=='-' || (c>='0'&&c<='9')) break;
        pos++;
    }
    if(pos>=len) return 0;
    int sgn=1;
    if(buf[pos]=='-'){ sgn=-1; pos++; }
    int v=0;
    while(pos<len && buf[pos]>='0' && buf[pos]<='9'){ v=v*10+(buf[pos]-'0'); pos++; }
    return sgn*v;
}
int main(){
    len=(int)fread(buf,1,sizeof(buf)-1,stdin);
    buf[len]=0; pos=0;
    int cs=0;
    while(true){
        int T=nxtInt();
        if(T==0) break;
        cs++;
        int NA=nxtInt();
        vector<int> fa(NA+1,0);
        vector<vector<int> > ta(NA+1, vector<int>(T,-1));
        for(int i=0;i<NA;i++){
            fa[i]=nxtInt();
            for(int c=0;c<T;c++) ta[i][c]=nxtInt();
        }
        for(int c=0;c<T;c++) ta[NA][c]=-1;
        int NB=nxtInt();
        vector<int> fb(NB+1,0);
        vector<vector<int> > tb(NB+1, vector<int>(T,-1));
        for(int i=0;i<NB;i++){
            fb[i]=nxtInt();
            for(int c=0;c<T;c++) tb[i][c]=nxtInt();
        }
        for(int c=0;c<T;c++) tb[NB][c]=-1;
        int WA=NA+1, WB=NB+1;
        vector<char> vis((size_t)WA*WB, 0);
        vector<int> q; q.reserve((size_t)WA*WB);
        q.push_back(0);
        vis[0]=1;
        bool same=true;
        size_t head=0;
        while(head<q.size()){
            int s=q[head++];
            int a=s/WB, b=s%WB;
            if(fa[a]!=fb[b]){ same=false; break; }
            for(int c=0;c<T;c++){
                int na=ta[a][c]; if(na<0) na=NA;
                int nb=tb[b][c]; if(nb<0) nb=NB;
                int ns=na*WB+nb;
                if(!vis[ns]){ vis[ns]=1; q.push_back(ns); }
            }
        }
        printf("Case #%d: %s\n", cs, same?"Yes":"No");
    }
    return 0;
}
