#include <bits/stdc++.h>
using namespace std;
const int P=5040;
static unsigned char vis[25][25][P];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        vector<string> g(N),per(N);
        for(int i=0;i<N;i++) cin>>g[i];
        for(int i=0;i<N;i++) cin>>per[i];
        memset(vis,0,sizeof(vis));
        auto open_=[&](int r,int c,long long t)->bool{
            char ch=g[r][c], pc=per[r][c];
            if(pc=='0') return ch!='*';
            long long p=pc-'0';
            long long m=t%(2*p);
            if(ch=='*') return m>=p;
            else return m<p;
        };
        if(!open_(0,0,0)){ printf("NO\n"); continue; }
        vector<int> cur, nxt;
        cur.push_back(0);
        vis[0][0][0]=1;
        int ans=-1;
        for(long long t=0; !cur.empty(); t++){
            int nt=(int)((t+1)%P);
            nxt.clear();
            for(int cell: cur){
                int r=cell/N, c=cell%N;
                static const int dr[5]={0,0,0,1,-1}, dc[5]={0,1,-1,0,0};
                for(int k=0;k<5;k++){
                    int nr=r+dr[k], nc=c+dc[k];
                    if(nr<0||nr>=N||nc<0||nc>=N) continue;
                    if(vis[nr][nc][nt]) continue;
                    if(!open_(nr,nc,t+1)) continue;
                    if(nr==N-1&&nc==N-1){ ans=(int)(t+1); break; }
                    vis[nr][nc][nt]=1;
                    nxt.push_back(nr*N+nc);
                }
                if(ans>=0) break;
            }
            if(ans>=0) break;
            cur.swap(nxt);
        }
        if(ans>=0) printf("%d\n",ans); else printf("NO\n");
    }
    return 0;
}
