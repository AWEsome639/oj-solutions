#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static char ibuf[1<<20];
static int ipos=0, ilen=0;
static inline int readInt(){
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9')){ if(ibuf[ipos]=='-') return 0; ipos++; }
    if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return -1; }
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9')) ipos++;
    if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return -1; while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9')) ipos++; }
    int x=0;
    while(true){
        while(ipos<ilen && ibuf[ipos]>='0' && ibuf[ipos]<='9'){ x=x*10+(ibuf[ipos]-'0'); ipos++; }
        if(ipos<ilen) break;
        ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0;
        if(ilen<=0) break;
        if(ibuf[0]<'0'||ibuf[0]>'9') break;
    }
    return x;
}
int main(){
    int N=readInt();
    if(N<=0) return 0;
    int W=(N+63)>>6;
    vector<vector<ull>> adj(N, vector<ull>(W,0)), rev(N, vector<ull>(W,0));
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            int x=readInt();
            if(x==1){
                adj[i][j>>6] |= 1ULL<<(j&63);
                rev[j][i>>6] |= 1ULL<<(i&63);
            }
        }
    }
    string out;
    out.reserve((size_t)N*8);
    vector<ull> visited(W), frontier(W), nxt(W);
    for(int s=0;s<N;s++){
        fill(visited.begin(), visited.end(), 0);
        fill(frontier.begin(), frontier.end(), 0);
        visited[s>>6] |= 1ULL<<(s&63);
        frontier[s>>6] |= 1ULL<<(s&63);
        int ans=-1;
        for(int d=0;;d++){
            bool hit=false;
            for(int w=0;w<W;w++) if(frontier[w] & rev[s][w]){ hit=true; break; }
            if(hit){ ans=d+1; break; }
            fill(nxt.begin(), nxt.end(), 0);
            for(int w=0;w<W;w++){
                ull bits=frontier[w];
                while(bits){
                    int b=__builtin_ctzll(bits);
                    int u=(w<<6)+b;
                    if(u<N){
                        const ull* row=adj[u].data();
                        for(int k=0;k<W;k++) nxt[k] |= row[k];
                    }
                    bits &= bits-1;
                }
            }
            bool any=false;
            for(int w=0;w<W;w++){
                nxt[w] &= ~visited[w];
                if(nxt[w]) any=true;
            }
            if(!any) break;
            for(int w=0;w<W;w++) visited[w] |= nxt[w];
            frontier.swap(nxt);
        }
        if(ans<0) out += "NO WAY\n";
        else { out += to_string(ans); out += '\n'; }
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
