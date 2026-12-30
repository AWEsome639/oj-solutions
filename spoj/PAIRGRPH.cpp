#include <cstdio>
#include <algorithm>
#include <climits>
using namespace std;

int main(){
    int N,MA,MB;
    int ia,ib,da,db;
    int tc=0;
    while(scanf("%d %d %d",&N,&MA,&MB)==3){
        if(N==0&&MA==0&&MB==0) break;
        scanf("%d %d %d %d",&ia,&ib,&da,&db);
        int ea[64], eb[64];
        for(int i=0;i<MA;i++) scanf("%d %d",&ea[2*i],&ea[2*i+1]);
        for(int i=0;i<MB;i++) scanf("%d %d",&eb[2*i],&eb[2*i+1]);
        bool gA[8][8], gB[8][8];
        for(int i=0;i<N;i++) for(int j=0;j<N;j++){ gA[i][j]=false; gB[i][j]=false; }
        for(int i=0;i<MA;i++){ int u=ea[2*i], v=ea[2*i+1]; gA[u][v]=gA[v][u]=true; }
        for(int i=0;i<MB;i++){ int u=eb[2*i], v=eb[2*i+1]; gB[u][v]=gB[v][u]=true; }
        int p[8];
        for(int i=0;i<N;i++) p[i]=i;
        int best=INT_MAX;
        do {
            int cost=0;
            for(int u=0;u<N && cost<best;u++) for(int v=u+1;v<N && cost<best;v++){
                bool a=gA[u][v], b=gB[p[u]][p[v]];
                if(a&&!b) cost += min(da, ib);
                else if(!a&&b) cost += min(db, ia);
            }
            if(cost<best) best=cost;
        } while(next_permutation(p,p+N));
        printf("Case #%d: %d\n", ++tc, best);
    }
    return 0;
}
