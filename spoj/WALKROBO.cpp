#include <bits/stdc++.h>
using namespace std;

static int dxs[16], dys[16];
static int gv[20][20];
static int dist_[230*4096+10];

int main(){
    int M,N,K,T,cas=0;
    while(scanf("%d %d %d %d",&M,&N,&K,&T)==4){
        if(M==0&&N==0&&K==0&&T==0) break;
        for(int i=0;i<K;i++) scanf("%d %d",&dxs[i],&dys[i]);
        int init=0;
        for(int i=0;i<T;i++){ int v; scanf("%d",&v); if(v>0&&v<=K) init |= (1<<(v-1)); }
        for(int i=0;i<M;i++) for(int j=0;j<N;j++) scanf("%d",&gv[i][j]);
        int cells=M*N;
        int total=cells<<K;
        int target=((M-1)*N+(N-1));
        bool found=false; int ans=-1;
        // BFS from (0,0) bottom-left: y=0 is last printed row -> grid[M-1-y][x]
        vector<int> queue_; queue_.reserve(total);
        for(int i=0;i<total;i++) dist_[i]=-1;
        int s0=init;                 // x=0,y=0 -> cell index 0 (y*N+x)
        dist_[s0]=0; queue_.push_back(s0);
        size_t head=0;
        while(head<queue_.size()){
            int s=queue_[head++];
            int mask=s & ((1<<K)-1);
            int cell=s>>K;
            int dcell=dist_[s];
            int y=cell/N, x=cell%N;
            if(cell==target){ ans=dcell; found=true; break; }
            // learn at this cell
            int dl=gv[M-1-y][x];
            if(dl>0&&dl<=K){
                int bit=1<<(dl-1);
                if(!(mask&bit)){
                    int ns=s|bit;
                    if(dist_[ns]<0){ dist_[ns]=dcell+1; queue_.push_back(ns); }
                }
            }
            for(int b=0;b<K;b++){
                if(!(mask&(1<<b))) continue;
                int nx=x+dxs[b], ny=y+dys[b];
                if(nx<0||nx>=N||ny<0||ny>=M) continue;
                int ns=((ny*N+nx)<<K)|mask;
                if(dist_[ns]<0){ dist_[ns]=dcell+1; queue_.push_back(ns); }
            }
        }
        printf("Case #%d: %d\n",++cas, found?ans:-1);
    }
    return 0;
}
