#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int N, cas=0;
    while(scanf("%d",&N)==1 && N>0){
        vector<vector<int> > g(N, vector<int>(N));
        for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%d",&g[i][j]);
        bool ok=true;
        int rings=(N+1)/2;
        for(int r=0;r<rings && ok;r++){
            vector<int> cur, tgt;
            int lo=r, hi=N-1-r;
            /* top row left->right */
            for(int x=lo;x<=hi;x++){ cur.push_back(g[lo][x]); tgt.push_back(lo*N+x+1); }
            /* right column down */
            for(int y=lo+1;y<=hi;y++){ cur.push_back(g[y][hi]); tgt.push_back(y*N+hi+1); }
            /* bottom row right->left */
            for(int x=hi-1;x>=lo;x--){ cur.push_back(g[hi][x]); tgt.push_back(hi*N+x+1); }
            /* left column up */
            for(int y=hi-1;y>=lo+1;y--){ cur.push_back(g[y][lo]); tgt.push_back(y*N+lo+1); }
            int L=(int)cur.size();
            if(L==0) continue;
            /* find offset: position of tgt[0] inside cur */
            int off=-1;
            for(int s=0;s<L;s++) if(cur[s]==tgt[0]){ off=s; break; }
            if(off<0){ ok=false; break; }
            for(int k=0;k<L;k++) if(cur[(off+k)%L]!=tgt[k]){ ok=false; break; }
        }
        printf("%d. %s\n", ++cas, ok?"YES":"NO");
    }
    return 0;
}
