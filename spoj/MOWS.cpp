#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
static char buf[1<<22];
int bufPos=0, bufLen=0;
inline int gc(){ if(bufPos>=bufLen){ bufLen=(int)fread(buf,1,sizeof(buf),stdin); bufPos=0; if(bufLen<=0) return -1; } return buf[bufPos++]; }
inline bool readInt(int &out){
    int c=gc(); while(c!=-1 && (c<'0'||c>'9') && c!='-') c=gc();
    if(c==-1) return false;
    bool neg=false; if(c=='-'){ neg=true; c=gc(); }
    int v=0;
    while(c>='0'&&c<='9'){ v=v*10+(c-'0'); c=gc(); }
    out = neg? -v : v; return true;
}
int main(){
    int T; if(!readInt(T)) return 0;
    while(T--){
        int H,P,S; readInt(H); readInt(P); readInt(S);
        int n=H+P;
        vector<int> head(n,-1), nxt(S), to(S);
        vector<int> rhead(n,-1), rnxt(S), rto(S);
        for(int e=0;e<S;e++){
            int a,b; readInt(a); readInt(b);
            int u = (a>=1001)? (H + (a-1001)) : (a-1);
            int v = (b>=1001)? (H + (b-1001)) : (b-1);
            to[e]=v; nxt[e]=head[u]; head[u]=e;
            rto[e]=u; rnxt[e]=rhead[v]; rhead[v]=e;
        }
        vector<char> vis(n,0);
        vector<int> order; order.reserve(n);
        vector<int> st, it;
        for(int s=0;s<n;s++){
            if(vis[s]) continue;
            vis[s]=1; st.push_back(s); it.push_back(head[s]);
            while(!st.empty()){
                int u=st.back();
                int e=it.back();
                if(e==-1){ order.push_back(u); st.pop_back(); it.pop_back(); continue; }
                it.back()=nxt[e];
                int v=to[e];
                if(!vis[v]){ vis[v]=1; st.push_back(v); it.push_back(head[v]); }
            }
        }
        vector<int> comp(n,-1);
        int cid=0;
        vector<long long> cnt; cnt.reserve(n);
        for(int k=n-1;k>=0;k--){
            int s=order[k];
            if(comp[s]!=-1) continue;
            long long c=0;
            comp[s]=cid; st.clear(); st.push_back(s);
            while(!st.empty()){
                int u=st.back(); st.pop_back();
                if(u>=H) c++;
                for(int e=rhead[u]; e!=-1; e=rnxt[e]){
                    int v=rto[e];
                    if(comp[v]==-1){ comp[v]=cid; st.push_back(v); }
                }
            }
            cnt.push_back(c); cid++;
        }
        long long best=-1; int bi=1;
        for(int h=0;h<H;h++){
            long long c=cnt[comp[h]];
            if(c>best){ best=c; bi=h+1; }
        }
        printf("%d %lld\n", bi, best);
    }
    return 0;
}
