#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int M,N; if(scanf("%d %d",&M,&N)!=2) return 0;
        int A,B; scanf("%d %d",&A,&B);
        vector<vector<int>> v(M, vector<int>(N));
        for(int i=0;i<M;i++) for(int j=0;j<N;j++) scanf("%d",&v[i][j]);
        const int MAXS=700, OFF=MAXS, W=2*MAXS+1;
        vector<vector<unsigned char>> cur(N, vector<unsigned char>(W,0)), nxt(N, vector<unsigned char>(W,0));
        for(int j=0;j<N;j++){ int s=v[0][j]; if(s>=-MAXS&&s<=MAXS) cur[j][s+OFF]=1; }
        for(int i=1;i<M;i++){
            for(int j=0;j<N;j++) fill(nxt[j].begin(), nxt[j].end(), (unsigned char)0);
            for(int j=0;j<N;j++){
                int add=v[i][j];
                for(int dj=-1;dj<=1;dj++){
                    int pj=j+dj; if(pj<0||pj>=N) continue;
                    for(int s=-MAXS;s<=MAXS;s++){
                        if(!cur[pj][s+OFF]) continue;
                        int ns=s+add;
                        if(ns>=-MAXS&&ns<=MAXS) nxt[j][ns+OFF]=1;
                    }
                }
            }
            cur.swap(nxt);
        }
        int mn=1000000, mx=-1000000;
        for(int j=0;j<N;j++) for(int s=-MAXS;s<=MAXS;s++){
            if(!cur[j][s+OFF]) continue;
            if(s>=A&&s<=B){ if(s<mn) mn=s; if(s>mx) mx=s; }
        }
        if(mn==1000000) printf("NO NO\n");
        else printf("%d %d\n", mn, mx);
    }
    return 0;
}
