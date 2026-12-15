#include <bits/stdc++.h>
using namespace std;

struct FastIn {
    static const int SZ=1<<20;
    char buf[SZ]; size_t p=0,len=0;
    inline char getch(){
        if(p>=len){ len=fread(buf,1,SZ,stdin); p=0; if(!len) return 0; }
        return buf[p++];
    }
    inline int nextInt(){
        char c; do{ c=getch(); if(!c) return 0; }while(c<=' ');
        int x=0;
        while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=getch(); }
        return x;
    }
};

int main(){
    FastIn in;
    int n=in.nextInt();
    int m=in.nextInt();
    if(n==0 && m==0) return 0;
    vector<int> parity(n+1,0);
    vector<int> ba, bb;
    ba.reserve(m); bb.reserve(m);
    for(int i=0;i<m;i++){
        int a=in.nextInt(), b=in.nextInt(), s=in.nextInt(), t=in.nextInt();
        if(s!=t){
            parity[a]^=1; parity[b]^=1;
            ba.push_back(a); bb.push_back(b);
        }
    }
    for(int v=1;v<=n;v++) if(parity[v]){
        printf("NIE\n"); return 0;
    }
    int B=(int)ba.size();
    if(B==0){ printf("0\n"); return 0; }
    vector<int> head(n+1,-1), to(2*B), nxt(2*B), eid(2*B);
    int ec=0;
    auto add=[&](int u,int v,int id){
        to[ec]=v; eid[ec]=id; nxt[ec]=head[u]; head[u]=ec++;
    };
    for(int i=0;i<B;i++){ add(ba[i],bb[i],i); add(bb[i],ba[i],i); }
    vector<int> ptr=head;
    vector<char> used(B,0);
    vector<int> pos(n+1,-1);
    vector<int> path; path.reserve(n+1);
    vector<int> estack; estack.reserve(n+1);
    vector<int> work; work.reserve(n);
    for(int v=1;v<=n;v++) if(head[v]!=-1) work.push_back(v);
    vector<int> out;
    out.reserve((size_t)B*2);
    int cycles=0;
    while(!work.empty()){
        int s=work.back(); work.pop_back();
        // get unused at s
        int &ps=ptr[s];
        while(ps!=-1 && used[eid[ps]]) ps=nxt[ps];
        if(ps==-1) continue;
        path.clear(); estack.clear();
        path.push_back(s); pos[s]=0;
        while(true){
            int cur=path.back();
            int &pe=ptr[cur];
            while(pe!=-1 && used[eid[pe]]) pe=nxt[pe];
            if(pe==-1){
                // should not happen unless path size 1
                if(path.size()==1){ pos[s]=-1; break; }
                // safety: break outer? shouldn't happen
                break;
            }
            int e=pe;
            pe=nxt[e];
            used[eid[e]]=1;
            int u=to[e];
            estack.push_back(e);
            int pu=pos[u];
            if(pu!=-1){
                int L=(int)path.size();
                int k=L-pu;
                out.push_back(k);
                for(int idx=pu; idx<L; idx++) out.push_back(path[idx]);
                out.push_back(u);
                cycles++;
                for(int idx=pu+1; idx<L; idx++) pos[path[idx]]=-1;
                path.resize(pu+1);
                estack.resize(pu);
            } else {
                pos[u]=(int)path.size();
                path.push_back(u);
            }
        }
    }
    // output
    static char obuf[1<<20];
    size_t op=0;
    auto putInt=[&](int x){
        char tmp[12]; int tl=0;
        if(x==0) tmp[tl++]='0';
        while(x>0){ tmp[tl++]='0'+(x%10); x/=10; }
        for(int i=tl-1;i>=0;i--){ obuf[op++]=tmp[i]; if(op>=sizeof(obuf)-20){ fwrite(obuf,1,op,stdout); op=0; } }
    };
    putInt(cycles); obuf[op++]='\n';
    for(size_t i=0;i<out.size();){
        int k=out[i++];
        putInt(k);
        for(int j=0;j<=k;j++){ obuf[op++]=' '; putInt(out[i++]); }
        obuf[op++]='\n';
    }
    if(op) fwrite(obuf,1,op,stdout);
    return 0;
}
