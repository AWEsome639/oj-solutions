#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int N,M,A,B,cas=0;
    while(scanf("%d %d %d %d",&N,&M,&A,&B)==4){
        if(N==0 && M==0 && A==0 && B==0) break;
        vector<vector<char> > adj(N, vector<char>(N,0));
        for(int e=0;e<M;e++){
            int x,y; scanf("%d %d",&x,&y);
            if(x<0||x>=N||y<0||y>=N||x==y) continue;
            adj[x][y]=adj[y][x]=1;
        }
        vector<char> in(N,1);
        int cnt=N;
        bool changed=true;
        while(changed){
            changed=false;
            for(int i=0;i<N;i++){
                if(!in[i]) continue;
                int acq=0;
                for(int j=0;j<N;j++) if(in[j] && j!=i && adj[i][j]) acq++;
                int non=cnt-1-acq;
                if(acq<A || non<B){ in[i]=0; cnt--; changed=true; }
            }
        }
        printf("Case #%d: %d\n",++cas,cnt);
    }
    return 0;
}
