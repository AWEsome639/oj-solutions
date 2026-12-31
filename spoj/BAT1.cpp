#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int T;if(scanf("%d",&T)!=1)return 0;
    const int NEG=-1000000000;
    while(T--){
        int n,m,k;
        if(scanf("%d %d %d",&n,&m,&k)!=3)break;
        vector<int> oc(n);
        for(int i=0;i<n;i++)scanf("%d",&oc[i]);
        vector<int> cst(n*m);
        for(int i=0;i<n*m;i++)scanf("%d",&cst[i]);
        vector<int> rat(n*m);
        for(int i=0;i<n*m;i++)scanf("%d",&rat[i]);
        vector<int> G(k+1,0);            /* global at-most */
        vector<int> g(k+1,NEG);
        for(int b=0;b<n;b++){
            fill(g.begin(),g.end(),NEG);
            int open=oc[b];
            if(open<=k){
                g[open]=0;
                for(int c=open+1;c<=k;c++){
                    int best=g[c];
                    for(int j=0;j<m;j++){
                        int cc=cst[b*m+j], rr=rat[b*m+j];
                        if(cc<=0)continue;
                        if(c-cc>=open&&g[c-cc]>NEG){
                            int v=g[c-cc]+rr;
                            if(v>best)best=v;
                        }
                    }
                    g[c]=best;
                }
                for(int c=1;c<=k;c++)if(g[c]<g[c-1])g[c]=g[c-1];
            }else{
                fill(g.begin(),g.end(),0);
                for(int c=0;c<=k;c++)g[c]=0;
            }
            vector<int> ng(k+1,0);
            for(int c=0;c<=k;c++){
                int best=G[c];
                for(int c2=0;c2<=c;c2++)if(g[c2]>NEG){
                    int v=G[c-c2]+g[c2];
                    if(v>best)best=v;
                }
                ng[c]=best;
            }
            G.swap(ng);
        }
        printf("%d\n",G[k]);
    }
    return 0;
}
