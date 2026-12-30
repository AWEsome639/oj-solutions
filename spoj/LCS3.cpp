#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static vector<int> pos[10001];
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    for(int i=0;i<N;i++){ int v; scanf("%d",&v); pos[v].push_back(i); }
    int Q; scanf("%d",&Q);
    while(Q--){
        int M; scanf("%d",&M);
        vector<int> q(M);
        for(int i=0;i<M;i++) scanf("%d",&q[i]);
        int bestLen=-1; vector<int> best;
        for(int mask=0; mask<(1<<M); mask++){
            vector<int> cand;
            for(int i=0;i<M;i++) if(mask>>i&1) cand.push_back(q[i]);
            if((int)cand.size()<bestLen) continue;
            int cur=-1; bool ok=true;
            for(size_t i=0;i<cand.size();i++){
                const vector<int> &p=pos[cand[i]];
                vector<int>::const_iterator it=upper_bound(p.begin(),p.end(),cur);
                if(it==p.end()){ ok=false; break; }
                cur=*it;
            }
            if(!ok) continue;
            int len=cand.size();
            if(len>bestLen || (len==bestLen && cand<best)){ bestLen=len; best=cand; }
        }
        if(bestLen<0) bestLen=0;
        printf("%d",bestLen);
        for(size_t i=0;i<best.size();i++) printf(" %d",best[i]);
        printf("\n");
    }
    return 0;
}
