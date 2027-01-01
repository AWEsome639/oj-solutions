#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<unsigned> adj(N,0);
    for(int i=0;i<N;i++) adj[i]|=1u<<i;
    for(int i=0;i<M;i++){int x,y; scanf("%d %d",&x,&y); --x;--y; adj[x]|=1u<<y; adj[y]|=1u<<x;}
    int best=1;
    for(unsigned mask=1; mask< (1u<<N); mask++){
        bool ok=true; int cnt=0;
        for(int i=0;i<N && ok;i++) if(mask>>i&1){ cnt++; if((adj[i]&mask)!=mask) ok=false; }
        if(ok && cnt>best) best=cnt;
    }
    printf("%d\n",best);
    return 0;
}
