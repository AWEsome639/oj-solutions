#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
#include <climits>
using namespace std;

int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    static char rowbuf[4005];
    vector<string> grid(N);
    for(int i=0;i<N;i++){
        scanf("%s", rowbuf);
        grid[i]=rowbuf;
    }
    // vertical candidates
    vector<int> vId((size_t)N*M, 0); // encoded vid+1
    int V=0;
    for(int j=0;j<M;j++){
        for(int i=0;i+2<N;i++){
            if(grid[i][j]=='R' && grid[i+1][j]=='G' && grid[i+2][j]=='W'){
                int enc=V+1; V++;
                vId[(size_t)i*M+j]=enc;
                vId[(size_t)(i+1)*M+j]=enc;
                vId[(size_t)(i+2)*M+j]=enc;
                i+=2; // disjoint anyway; skip
            }
        }
    }
    // horizontal candidates -> adjacency to vertical ids (encoded, 0 = none)
    int maxH = 0;
    // worst number of horizontal triples <= N*M/3 roughly but allocate dynamic
    vector<int> adj;
    adj.reserve(0);
    int H=0;
    // We'll use 3 slots per horizontal; reserve estimate min(N*M, 3000000)*3
    {
        long long cells=(long long)N*M;
        long long maxTriples=cells/3 + 1;
        if(maxTriples > 3000000LL) maxTriples=3000000LL;
        adj.reserve((size_t)maxTriples*3);
    }
    for(int i=0;i<N;i++){
        const string &g=grid[i];
        for(int j=0;j+2<M;j++){
            if(g[j]=='R' && g[j+1]=='G' && g[j+2]=='W'){
                size_t base=(size_t)i*M+j;
                adj.push_back(vId[base]);
                adj.push_back(vId[base+1]);
                adj.push_back(vId[base+2]);
                H++;
                j+=2;
            }
        }
    }
    // Now size adj = 3*H
    // vId is no longer needed; release it to lower peak memory
    vId.clear(); vId.shrink_to_fit();
    vector<int> pairU(H,-1), pairV(V,-1), stU(H), stChoice(H);
    vector<unsigned char> stEdge(H);
    int matching=0;
    // greedy initial matching
    for(int u=0;u<H;u++){
        int base=3*u;
        for(int k=0;k<3;k++){
            int enc=adj[base+k];
            if(!enc) continue;
            int v=enc-1;
            if(pairV[v]==-1){
                pairU[u]=v; pairV[v]=u; matching++;
                break;
            }
        }
    }
    vector<int> vis(H,0);
    int stamp=0;
    // iterative Kuhn augment for unmatched left nodes
    for(int root=0;root<H;root++){
        if(pairU[root]!=-1) continue;
        stamp++;
        int top=0;
        stU[0]=root; stEdge[0]=0; vis[root]=stamp;
        bool aug=false;
        while(top>=0){
            int u=stU[top];
            bool down=false;
            int base=3*u;
            while(stEdge[top]<3){
                int enc=adj[base+stEdge[top]];
                stEdge[top]++;
                if(!enc) continue;
                int v=enc-1;
                int u2=pairV[v];
                if(u2==-1){
                    // augment along stack
                    pairU[u]=v; pairV[v]=u;
                    for(int t=top-1;t>=0;t--){
                        int uu=stU[t]; int vv=stChoice[t];
                        pairU[uu]=vv; pairV[vv]=uu;
                    }
                    aug=true; matching++; break;
                }
                if(vis[u2]!=stamp){
                    vis[u2]=stamp;
                    stChoice[top]=v;
                    top++;
                    stU[top]=u2; stEdge[top]=0;
                    down=true; break;
                }
            }
            if(aug) break;
            if(down) continue;
            top--;
        }
    }
    long long ans=(long long)H + V - matching;
    printf("%lld\n", ans);
    return 0;
}
